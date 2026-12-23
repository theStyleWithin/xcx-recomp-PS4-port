// runtime/platform/ps4_sdl.c on a PC: its event queue, controller mapping and audio mixer over stand-ins for the
// console's calls and the few platform functions it uses (one thread, so the locks do nothing). Needs SDL3's headers
// only, not the library:
//   clang -std=gnu11 -Wall -I runtime -I SDL3/include -I Vulkan-Headers/include
//         tests/ps4_sdl_test.c runtime/platform/ps4_sdl.c -lm -o build/ps4_sdl_test
#include <assert.h>
#include <stdio.h>
#include <string.h>

#include <vulkan/vulkan.h>

#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>

#include "platform/platform.h"
#include "platform/ps4_hw.h"

static uint64_t now;
uint64_t plat_now_ns(void) { return now; }
void plat_mutex_init(PlatMutex *m) { (void)m; }
void plat_mutex_lock(PlatMutex *m) { (void)m; }
void plat_mutex_unlock(PlatMutex *m) { (void)m; }
void plat_rmutex_lock(PlatRMutex *m) { m->depth++; }
void plat_rmutex_unlock(PlatRMutex *m) { assert(m->depth--); }
void plat_once(PlatOnce *o, void (*fn)(void *), void *arg) { if (!o->state++) fn(arg); }
void plat_event_init(PlatEvent *e, int manual, int set) { (void)manual; e->set = set; }
void plat_event_set(PlatEvent *e) { e->set = 1; }
int plat_event_wait_ns(PlatEvent *e, uint64_t ns) { (void)e; now += ns; return 0; }
int plat_thread_spawn(PlatThreadFn fn, void *arg, const char *name, size_t stack) {
    (void)fn, (void)arg, (void)name, (void)stack;
    return 1;   // the test calls the mixer itself
}

static Ps4Pad hw_pad;
static uint8_t motors[2];
int ps4_hw_audio_open(void) { return 1; }
void ps4_hw_audio_write(const int16_t *g) { (void)g; }
int ps4_hw_pad_open(void) { return 1; }
void ps4_hw_pad_read(Ps4Pad *out) { *out = hw_pad; }
void ps4_hw_pad_rumble(uint8_t a, uint8_t b) { motors[0] = a, motors[1] = b; }
PFN_vkVoidFunction vkGetInstanceProcAddr(VkInstance i, const char *n) { (void)i, (void)n; return NULL; }

void ps4_sdl_audio_mix(int16_t out[2 * PS4_AUDIO_GRAIN]);

static int pulls;
static void pull(void *user, SDL_AudioStream *s, int additional, int total) {
    (void)user, (void)total;
    static float half[2 * PS4_AUDIO_GRAIN];
    for (int i = 0; i < 2 * PS4_AUDIO_GRAIN; i++) half[i] = 0.5f;
    pulls++;
    if (additional > 0) assert(SDL_PutAudioStreamData(s, half, additional));
}

int main(void) {
    SDL_Event e = {0};
    uint32_t type = SDL_RegisterEvents(2);
    assert(type >= SDL_EVENT_USER && SDL_RegisterEvents(1) == type + 2);
    assert(!SDL_WaitEventTimeout(&e, 5) && now >= 5000000);
    for (int i = 0; i < 3; i++) {
        SDL_Event p = {.user = {.type = type, .code = i}};
        assert(SDL_PushEvent(&p));
    }
    for (int i = 0; i < 3; i++) assert(SDL_WaitEventTimeout(&e, 0) && e.user.code == i);

    int n = 9;
    SDL_free(SDL_GetGamepads(&n));
    assert(n == 0);
    hw_pad = (Ps4Pad){.connected = 1, .buttons = PS4_CROSS | PS4_TOUCH, .lx = 0, .ly = 255, .r2 = 255,
                      .accel = {0, 1, 0}};
    SDL_JoystickID *ids = SDL_GetGamepads(&n);
    assert(n == 1);
    SDL_Gamepad *g = SDL_OpenGamepad(ids[0]);
    SDL_free(ids);
    assert(SDL_GamepadConnected(g));
    assert(SDL_GetGamepadButton(g, SDL_GAMEPAD_BUTTON_SOUTH) && SDL_GetGamepadButton(g, SDL_GAMEPAD_BUTTON_BACK));
    assert(!SDL_GetGamepadButton(g, SDL_GAMEPAD_BUTTON_EAST) && !SDL_GetGamepadButton(g, SDL_GAMEPAD_BUTTON_GUIDE));
    assert(SDL_GetGamepadAxis(g, SDL_GAMEPAD_AXIS_LEFTX) == -32768 && SDL_GetGamepadAxis(g, SDL_GAMEPAD_AXIS_LEFTY) == 32767);
    assert(SDL_GetGamepadAxis(g, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) == 32767);
    float a[3];
    assert(SDL_GetGamepadSensorData(g, SDL_SENSOR_ACCEL, a, 3) && a[1] > 9.8f && a[1] < 9.82f);
    assert(SDL_RumbleGamepad(g, 0xffff, 0x8000, 100) && motors[0] == 255 && motors[1] == 128);
    now += 101000000;
    SDL_UpdateGamepads();
    assert(!motors[0] && !motors[1]);

    static int16_t out[2 * PS4_AUDIO_GRAIN];
    SDL_AudioSpec bad = {SDL_AUDIO_F32, 2, 44100};
    assert(!SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &bad, NULL, NULL));
    SDL_AudioSpec f = {SDL_AUDIO_F32, 2, PS4_AUDIO_RATE}, six = {SDL_AUDIO_S16LE, 6, PS4_AUDIO_RATE};
    SDL_AudioStream *music = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &f, pull, NULL);
    SDL_AudioStream *voice = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &six, NULL, NULL);
    assert(music && voice);
    ps4_sdl_audio_mix(out);
    assert(!pulls && !out[0]);   // paused until resumed
    assert(SDL_ResumeAudioStreamDevice(music) && SDL_ResumeAudioStreamDevice(voice));
    ps4_sdl_audio_mix(out);
    assert(pulls == 1 && out[0] == 16384 && out[2 * PS4_AUDIO_GRAIN - 1] == 16384);
    // 5.1 on top: front left only, at half gain; then more than the ring holds at first, and what is left queued
    static int16_t frames[3000][6];
    for (int i = 0; i < 3000; i++) frames[i][0] = 16384;
    assert(SDL_PauseAudioStreamDevice(music) && SDL_SetAudioStreamGain(voice, 0.5f));
    assert(SDL_PutAudioStreamData(voice, frames, sizeof frames));
    ps4_sdl_audio_mix(out);
    assert(out[0] == 8192 && out[1] == 0);
    assert(SDL_GetAudioStreamQueued(voice) == (3000 - PS4_AUDIO_GRAIN) * 12);
    for (int i = 0; i < 20; i++) ps4_sdl_audio_mix(out);
    assert(!SDL_GetAudioStreamQueued(voice) && !out[0]);
    SDL_DestroyAudioStream(voice);
    SDL_DestroyAudioStream(music);
    puts("ps4_sdl_test OK");
    return 0;
}
