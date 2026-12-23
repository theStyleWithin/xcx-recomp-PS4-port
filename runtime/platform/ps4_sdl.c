// The part of SDL3 the runtime uses, for the PS4, where there is no SDL: the same names over ps4_hw.h (controller,
// audio) and the headless surface of the linked-in display layer (ps4-kit). There is one "window", the TV at
// 1920x1080, no keyboard, mouse, clipboard or virtual joystick, and at most one controller.
#include <stdlib.h>
#include <string.h>

#include <vulkan/vulkan.h>

#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>

#include "platform/platform.h"
#include "platform/ps4_hw.h"

#define SCREEN_W 1920
#define SCREEN_H 1080

static const char *last_error = "";
static int fail(const char *why) {
    last_error = why;
    return 0;
}

const char *SDL_GetError(void) { return last_error; }
int SDL_GetVersion(void) { return SDL_VERSION; }
void SDL_free(void *p) { free(p); }
bool SDL_SetHint(const char *name, const char *value) { (void)name, (void)value; return true; }
bool SDL_Init(SDL_InitFlags flags) { (void)flags; return true; }
bool SDL_InitSubSystem(SDL_InitFlags flags) { (void)flags; return true; }
void SDL_QuitSubSystem(SDL_InitFlags flags) { (void)flags; }

// ---- events: a queue of the ones the runtime pushes itself. The console sends none.
#define EVENTS 64
static PlatMutex ev_lock;
static PlatEvent ev_there;   // auto-reset
static PlatOnce ev_once = PLAT_ONCE_INIT;
static SDL_Event ev[EVENTS];
static unsigned ev_head, ev_count;
static uint32_t ev_next = SDL_EVENT_USER;

static void ev_init(void *arg) {
    (void)arg;
    plat_mutex_init(&ev_lock);
    plat_event_init(&ev_there, 0, 0);
}

Uint32 SDL_RegisterEvents(int n) { return __atomic_fetch_add(&ev_next, (uint32_t)n, __ATOMIC_RELAXED); }
void SDL_SetEventEnabled(Uint32 type, bool on) { (void)type, (void)on; }

bool SDL_PushEvent(SDL_Event *e) {
    plat_once(&ev_once, ev_init, NULL);
    plat_mutex_lock(&ev_lock);
    int room = ev_count < EVENTS;
    if (room) ev[(ev_head + ev_count++) % EVENTS] = *e;
    plat_mutex_unlock(&ev_lock);
    if (!room) return fail("event queue full");
    plat_event_set(&ev_there);
    return true;
}

bool SDL_WaitEventTimeout(SDL_Event *e, Sint32 ms) {
    plat_once(&ev_once, ev_init, NULL);
    uint64_t end = plat_now_ns() + (uint64_t)(ms < 0 ? 0 : ms) * 1000000u;
    for (;;) {
        plat_mutex_lock(&ev_lock);
        int got = ev_count != 0;
        if (got) *e = ev[ev_head], ev_head = (ev_head + 1) % EVENTS, ev_count--;
        plat_mutex_unlock(&ev_lock);
        if (got) return true;
        uint64_t now = plat_now_ns();
        if (ms >= 0 && now >= end) return false;
        plat_event_wait_ns(&ev_there, ms < 0 ? 100000000u : end - now);
    }
}

// ---- the window and display
static int window;                  // its address stands for the one window
static bool fullscreen;
static const SDL_DisplayMode mode = {
    .displayID = 1, .format = SDL_PIXELFORMAT_ABGR8888, .w = SCREEN_W, .h = SCREEN_H, .pixel_density = 1,
    .refresh_rate = 60, .refresh_rate_numerator = 60, .refresh_rate_denominator = 1,
};

const char *SDL_GetCurrentVideoDriver(void) { return "ps4"; }
SDL_Window *SDL_CreateWindow(const char *title, int w, int h, SDL_WindowFlags flags) {
    (void)title, (void)w, (void)h, (void)flags;
    return (SDL_Window *)&window;
}
SDL_WindowFlags SDL_GetWindowFlags(SDL_Window *w) {
    (void)w;
    return SDL_WINDOW_VULKAN | SDL_WINDOW_INPUT_FOCUS | (fullscreen ? SDL_WINDOW_FULLSCREEN : 0);
}
SDL_WindowID SDL_GetWindowID(SDL_Window *w) { (void)w; return 1; }
float SDL_GetWindowDisplayScale(SDL_Window *w) { (void)w; return 1; }
float SDL_GetWindowPixelDensity(SDL_Window *w) { (void)w; return 1; }
bool SDL_GetWindowSizeInPixels(SDL_Window *w, int *wp, int *hp) {
    (void)w;
    if (wp) *wp = SCREEN_W;
    if (hp) *hp = SCREEN_H;
    return true;
}
bool SDL_SetWindowSize(SDL_Window *w, int x, int y) { (void)w, (void)x, (void)y; return true; }
bool SDL_SetWindowFullscreen(SDL_Window *w, bool on) { (void)w; fullscreen = on; return true; }
bool SDL_SetWindowFullscreenMode(SDL_Window *w, const SDL_DisplayMode *m) { (void)w, (void)m; return true; }
bool SDL_SyncWindow(SDL_Window *w) { (void)w; return true; }
bool SDL_SetWindowRelativeMouseMode(SDL_Window *w, bool on) { (void)w, (void)on; return true; }
SDL_DisplayID SDL_GetDisplayForWindow(SDL_Window *w) { (void)w; return 1; }
const SDL_DisplayMode *SDL_GetDesktopDisplayMode(SDL_DisplayID d) { (void)d; return &mode; }
const SDL_DisplayMode *SDL_GetCurrentDisplayMode(SDL_DisplayID d) { (void)d; return &mode; }
bool SDL_ScreenSaverEnabled(void) { return false; }
SDL_Keycode SDL_GetKeyFromScancode(SDL_Scancode sc, SDL_Keymod mod, bool key_event) {
    (void)mod, (void)key_event;
    return SDL_SCANCODE_TO_KEYCODE(sc);   // no keyboard, so no layout: a code that names no character
}
bool SDL_StartTextInput(SDL_Window *w) { (void)w; return true; }   // the on-screen grid takes the controller
bool SDL_StopTextInput(SDL_Window *w) { (void)w; return true; }
bool SDL_SetClipboardText(const char *text) { (void)text; return fail("no clipboard"); }
char *SDL_GetClipboardText(void) { return strdup(""); }

// ---- Vulkan: a headless surface; presenting it flips the TV
bool SDL_Vulkan_LoadLibrary(const char *path) { (void)path; return true; }   // the driver is linked in
char const *const *SDL_Vulkan_GetInstanceExtensions(Uint32 *n) {
    static const char *const ext[] = {VK_KHR_SURFACE_EXTENSION_NAME, VK_EXT_HEADLESS_SURFACE_EXTENSION_NAME};
    *n = 2;
    return ext;
}
bool SDL_Vulkan_GetPresentationSupport(VkInstance i, VkPhysicalDevice pd, Uint32 family) {
    (void)i, (void)pd, (void)family;
    return true;
}
bool SDL_Vulkan_CreateSurface(SDL_Window *w, VkInstance inst, const struct VkAllocationCallbacks *alloc,
                              VkSurfaceKHR *surface) {
    (void)w;
    PFN_vkCreateHeadlessSurfaceEXT create =
        (PFN_vkCreateHeadlessSurfaceEXT)vkGetInstanceProcAddr(inst, "vkCreateHeadlessSurfaceEXT");
    VkHeadlessSurfaceCreateInfoEXT info = {.sType = VK_STRUCTURE_TYPE_HEADLESS_SURFACE_CREATE_INFO_EXT};
    if (!create || create(inst, &info, alloc, surface) != VK_SUCCESS) return fail("no headless surface");
    return true;
}

// ---- the controller
#define PAD_ID 1
static PlatMutex pad_lock;
static Ps4Pad pad_now;
static uint64_t rumble_end;   // when to stop the motors, 0 while they rest
static int pad_object;        // its address stands for the open gamepad

static int pad_poll(void) {
    plat_mutex_lock(&pad_lock);
    if (ps4_hw_pad_open()) {
        ps4_hw_pad_read(&pad_now);
        if (rumble_end && plat_now_ns() >= rumble_end) ps4_hw_pad_rumble(0, 0), rumble_end = 0;
    }
    int there = pad_now.connected;
    plat_mutex_unlock(&pad_lock);
    return there;
}

void SDL_UpdateGamepads(void) { pad_poll(); }

SDL_JoystickID *SDL_GetGamepads(int *count) {
    int n = pad_poll();
    SDL_JoystickID *ids = calloc(2, sizeof *ids);
    if (ids && n) ids[0] = PAD_ID;
    if (count) *count = ids ? n : 0;
    return ids;
}
SDL_Gamepad *SDL_OpenGamepad(SDL_JoystickID id) {
    return id == PAD_ID ? (SDL_Gamepad *)&pad_object : NULL;
}
void SDL_CloseGamepad(SDL_Gamepad *g) { (void)g; }
bool SDL_GamepadConnected(SDL_Gamepad *g) { return g && pad_now.connected; }
SDL_JoystickID SDL_GetGamepadID(SDL_Gamepad *g) { return g ? PAD_ID : 0; }
SDL_Joystick *SDL_GetGamepadJoystick(SDL_Gamepad *g) { return (SDL_Joystick *)g; }
SDL_JoystickID SDL_GetJoystickID(SDL_Joystick *j) { return j ? PAD_ID : 0; }
const char *SDL_GetGamepadName(SDL_Gamepad *g) { (void)g; return "PS4 controller"; }
SDL_GamepadType SDL_GetGamepadType(SDL_Gamepad *g) { (void)g; return SDL_GAMEPAD_TYPE_PS4; }
SDL_PropertiesID SDL_GetGamepadProperties(SDL_Gamepad *g) { return g ? 1 : 0; }
bool SDL_GetBooleanProperty(SDL_PropertiesID props, const char *name, bool otherwise) {
    return props && !strcmp(name, SDL_PROP_GAMEPAD_CAP_RUMBLE_BOOLEAN) ? true : otherwise;
}

bool SDL_GetGamepadButton(SDL_Gamepad *g, SDL_GamepadButton b) {
    static const uint32_t bit[SDL_GAMEPAD_BUTTON_COUNT] = {
        [SDL_GAMEPAD_BUTTON_SOUTH] = PS4_CROSS,        [SDL_GAMEPAD_BUTTON_EAST] = PS4_CIRCLE,
        [SDL_GAMEPAD_BUTTON_WEST] = PS4_SQUARE,        [SDL_GAMEPAD_BUTTON_NORTH] = PS4_TRIANGLE,
        [SDL_GAMEPAD_BUTTON_BACK] = PS4_TOUCH,         [SDL_GAMEPAD_BUTTON_START] = PS4_OPTIONS,
        [SDL_GAMEPAD_BUTTON_LEFT_STICK] = PS4_L3,      [SDL_GAMEPAD_BUTTON_RIGHT_STICK] = PS4_R3,
        [SDL_GAMEPAD_BUTTON_LEFT_SHOULDER] = PS4_L1,   [SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER] = PS4_R1,
        [SDL_GAMEPAD_BUTTON_DPAD_UP] = PS4_UP,         [SDL_GAMEPAD_BUTTON_DPAD_DOWN] = PS4_DOWN,
        [SDL_GAMEPAD_BUTTON_DPAD_LEFT] = PS4_LEFT,     [SDL_GAMEPAD_BUTTON_DPAD_RIGHT] = PS4_RIGHT,
    };
    return g && b >= 0 && b < SDL_GAMEPAD_BUTTON_COUNT && (pad_now.buttons & bit[b]);
}

Sint16 SDL_GetGamepadAxis(SDL_Gamepad *g, SDL_GamepadAxis a) {
    if (!g || !pad_now.connected) return 0;
    switch (a) {
    case SDL_GAMEPAD_AXIS_LEFTX: return (Sint16)(pad_now.lx * 257 - 32768);
    case SDL_GAMEPAD_AXIS_LEFTY: return (Sint16)(pad_now.ly * 257 - 32768);
    case SDL_GAMEPAD_AXIS_RIGHTX: return (Sint16)(pad_now.rx * 257 - 32768);
    case SDL_GAMEPAD_AXIS_RIGHTY: return (Sint16)(pad_now.ry * 257 - 32768);
    case SDL_GAMEPAD_AXIS_LEFT_TRIGGER: return (Sint16)(pad_now.l2 * 32767 / 255);
    case SDL_GAMEPAD_AXIS_RIGHT_TRIGGER: return (Sint16)(pad_now.r2 * 32767 / 255);
    default: return 0;
    }
}

SDL_GamepadButtonLabel SDL_GetGamepadButtonLabel(SDL_Gamepad *g, SDL_GamepadButton b) {
    (void)g;
    switch (b) {
    case SDL_GAMEPAD_BUTTON_SOUTH: return SDL_GAMEPAD_BUTTON_LABEL_CROSS;
    case SDL_GAMEPAD_BUTTON_EAST: return SDL_GAMEPAD_BUTTON_LABEL_CIRCLE;
    case SDL_GAMEPAD_BUTTON_WEST: return SDL_GAMEPAD_BUTTON_LABEL_SQUARE;
    case SDL_GAMEPAD_BUTTON_NORTH: return SDL_GAMEPAD_BUTTON_LABEL_TRIANGLE;
    default: return SDL_GAMEPAD_BUTTON_LABEL_UNKNOWN;
    }
}

bool SDL_RumbleGamepad(SDL_Gamepad *g, Uint16 low, Uint16 high, Uint32 ms) {
    if (!g) return false;
    plat_mutex_lock(&pad_lock);
    ps4_hw_pad_rumble((uint8_t)(low >> 8), (uint8_t)(high >> 8));
    rumble_end = (low || high) && ms ? plat_now_ns() + (uint64_t)ms * 1000000u : 0;
    plat_mutex_unlock(&pad_lock);
    return true;
}
bool SDL_RumbleGamepadTriggers(SDL_Gamepad *g, Uint16 l, Uint16 r, Uint32 ms) {
    (void)g, (void)l, (void)r, (void)ms;
    return false;
}

// Motion. scePad is taken to report the controller's own axes, as SDL does (x right, y up, z toward the player);
// not checked on a console yet.
bool SDL_GamepadHasSensor(SDL_Gamepad *g, SDL_SensorType t) {
    return g && (t == SDL_SENSOR_ACCEL || t == SDL_SENSOR_GYRO);
}
bool SDL_SetGamepadSensorEnabled(SDL_Gamepad *g, SDL_SensorType t, bool on) {
    (void)on;
    return SDL_GamepadHasSensor(g, t);
}
float SDL_GetGamepadSensorDataRate(SDL_Gamepad *g, SDL_SensorType t) { (void)g, (void)t; return 250; }
bool SDL_GetGamepadSensorData(SDL_Gamepad *g, SDL_SensorType t, float *data, int n) {
    if (!SDL_GamepadHasSensor(g, t) || n < 3) return false;
    for (int i = 0; i < 3; i++)
        data[i] = t == SDL_SENSOR_ACCEL ? pad_now.accel[i] * SDL_STANDARD_GRAVITY : pad_now.gyro[i];
    return true;
}

// The virtual joystick of the test hook XCX_FAKE_PAD: none.
SDL_JoystickID SDL_AttachVirtualJoystick(const SDL_VirtualJoystickDesc *d) { (void)d; return (SDL_JoystickID)fail("no virtual joystick"); }
bool SDL_DetachVirtualJoystick(SDL_JoystickID id) { (void)id; return false; }
SDL_Joystick *SDL_OpenJoystick(SDL_JoystickID id) { (void)id; return NULL; }
void SDL_CloseJoystick(SDL_Joystick *j) { (void)j; }
bool SDL_SetJoystickVirtualAxis(SDL_Joystick *j, int axis, Sint16 v) { (void)j, (void)axis, (void)v; return false; }
bool SDL_SetJoystickVirtualButton(SDL_Joystick *j, int button, bool down) { (void)j, (void)button, (void)down; return false; }

// ---- audio: every stream is mixed into the one stereo output on a thread of its own, a grain at a time. As in SDL,
// a stream holds its own lock (recursive) while its callback runs, so the callback may put data.
#define STREAMS 16
struct SDL_AudioStream {
    PlatRMutex lock;
    SDL_AudioSpec spec;
    int frame;                     // bytes of one input frame
    float gain;
    bool running;
    SDL_AudioStreamCallback cb;
    void *user;
    uint8_t *data;                 // a ring of cap bytes: len queued from head
    size_t cap, head, len;
};

static PlatMutex streams_lock;     // the list; taken before a stream's lock
static SDL_AudioStream *streams[STREAMS];
static PlatOnce audio_once = PLAT_ONCE_INIT;
static int audio_ok;

static int16_t clamp16(float v) {
    return (int16_t)(v >= 1 ? 32767 : v <= -1 ? -32768 : v * 32768.f);
}

// One frame from the ring as stereo; 5.1 is FL FR C LFE BL BR, folded down without the LFE.
static void take_frame(SDL_AudioStream *s, float *lr) {
    float in[8] = {0};
    int f32 = s->spec.format == SDL_AUDIO_F32, size = f32 ? 4 : 2;
    for (int c = 0; c < s->spec.channels; c++) {
        uint8_t raw[4];
        for (int i = 0; i < size; i++) raw[i] = s->data[(s->head + (size_t)(c * size + i)) % s->cap];
        if (f32) memcpy(&in[c], raw, 4);
        else {
            int16_t v;
            memcpy(&v, raw, 2);
            in[c] = v / 32768.f;
        }
    }
    s->head = (s->head + (size_t)s->frame) % s->cap, s->len -= (size_t)s->frame;
    lr[0] = in[0], lr[1] = s->spec.channels == 1 ? in[0] : in[1];
    if (s->spec.channels == 6) {
        lr[0] += 0.707f * (in[2] + in[4]);
        lr[1] += 0.707f * (in[2] + in[5]);
    }
}

// Mixes the next grain of the running streams.
void ps4_sdl_audio_mix(int16_t out[2 * PS4_AUDIO_GRAIN]);
void ps4_sdl_audio_mix(int16_t out[2 * PS4_AUDIO_GRAIN]) {
    float sum[2 * PS4_AUDIO_GRAIN] = {0};
    plat_mutex_lock(&streams_lock);
    for (int i = 0; i < STREAMS; i++) {
        SDL_AudioStream *s = streams[i];
        if (!s) continue;
        plat_rmutex_lock(&s->lock);
        if (s->running) {
            int want = PS4_AUDIO_GRAIN * s->frame;
            if (s->cb) s->cb(s->user, s, (size_t)want > s->len ? want - (int)s->len : 0, want);
            for (int f = 0; f < PS4_AUDIO_GRAIN && s->len >= (size_t)s->frame; f++) {
                float lr[2];
                take_frame(s, lr);
                sum[2 * f] += lr[0] * s->gain, sum[2 * f + 1] += lr[1] * s->gain;
            }
        }
        plat_rmutex_unlock(&s->lock);
    }
    plat_mutex_unlock(&streams_lock);
    for (int i = 0; i < 2 * PS4_AUDIO_GRAIN; i++) out[i] = clamp16(sum[i]);
}

static void audio_main(void *arg) {
    (void)arg;
    static int16_t grain[2][2 * PS4_AUDIO_GRAIN];   // the output may still read the one before
    for (int n = 0;; n ^= 1) {
        ps4_sdl_audio_mix(grain[n]);
        ps4_hw_audio_write(grain[n]);
    }
}

static void audio_start(void *arg) {
    (void)arg;
    plat_mutex_init(&streams_lock);
    audio_ok = ps4_hw_audio_open() && plat_thread_spawn(audio_main, NULL, "audio", 0);
}

SDL_AudioStream *SDL_OpenAudioDeviceStream(SDL_AudioDeviceID dev, const SDL_AudioSpec *spec,
                                           SDL_AudioStreamCallback cb, void *user) {
    (void)dev;
    if (!spec || spec->freq != PS4_AUDIO_RATE || spec->channels < 1 || spec->channels > 8 ||
        (spec->format != SDL_AUDIO_F32 && spec->format != SDL_AUDIO_S16LE)) {
        fail("audio format not supported (48000 Hz, 16-bit or float)");
        return NULL;
    }
    plat_once(&audio_once, audio_start, NULL);
    SDL_AudioStream *s = audio_ok ? calloc(1, sizeof *s) : NULL;
    if (!s) {
        fail("no audio output");
        return NULL;
    }
    s->spec = *spec, s->cb = cb, s->user = user, s->gain = 1;
    s->frame = spec->channels * (spec->format == SDL_AUDIO_F32 ? 4 : 2);
    plat_mutex_lock(&streams_lock);
    int i = 0;
    while (i < STREAMS && streams[i]) i++;
    if (i < STREAMS) streams[i] = s;
    plat_mutex_unlock(&streams_lock);
    if (i < STREAMS) return s;   // paused until resumed, as SDL's
    free(s);
    fail("too many audio streams");
    return NULL;
}

void SDL_DestroyAudioStream(SDL_AudioStream *s) {
    if (!s) return;
    plat_mutex_lock(&streams_lock);   // the mixer is done with it once this is taken
    for (int i = 0; i < STREAMS; i++)
        if (streams[i] == s) streams[i] = NULL;
    plat_mutex_unlock(&streams_lock);
    free(s->data);
    free(s);
}

#define LOCKED(s, what) (plat_rmutex_lock(&(s)->lock), what, plat_rmutex_unlock(&(s)->lock))

bool SDL_PutAudioStreamData(SDL_AudioStream *s, const void *buf, int len) {
    if (!s || len < 0) return fail("bad audio data");
    plat_rmutex_lock(&s->lock);
    if (s->len + (size_t)len > s->cap) {
        size_t cap = s->cap ? s->cap : 16384;
        while (cap < s->len + (size_t)len) cap *= 2;
        uint8_t *p = malloc(cap);
        if (!p) {
            plat_rmutex_unlock(&s->lock);
            return fail("out of memory");
        }
        for (size_t i = 0; i < s->len; i++) p[i] = s->data[(s->head + i) % s->cap];
        free(s->data);
        s->data = p, s->cap = cap, s->head = 0;
    }
    if (len) {
        size_t at = (s->head + s->len) % s->cap, first = s->cap - at < (size_t)len ? s->cap - at : (size_t)len;
        memcpy(s->data + at, buf, first);
        memcpy(s->data, (const uint8_t *)buf + first, (size_t)len - first);
        s->len += (size_t)len;
    }
    plat_rmutex_unlock(&s->lock);
    return true;
}

int SDL_GetAudioStreamQueued(SDL_AudioStream *s) {
    int n;
    if (!s) return -1;
    LOCKED(s, n = (int)s->len);
    return n;
}
bool SDL_ClearAudioStream(SDL_AudioStream *s) { return s && (LOCKED(s, s->len = s->head = 0), true); }
bool SDL_SetAudioStreamGain(SDL_AudioStream *s, float gain) { return s && (LOCKED(s, s->gain = gain), true); }
bool SDL_SetAudioStreamGetCallback(SDL_AudioStream *s, SDL_AudioStreamCallback cb, void *user) {
    return s && (LOCKED(s, (s->cb = cb, s->user = user)), true);
}
bool SDL_ResumeAudioStreamDevice(SDL_AudioStream *s) { return s && (LOCKED(s, s->running = true), true); }
bool SDL_PauseAudioStreamDevice(SDL_AudioStream *s) { return s && (LOCKED(s, s->running = false), true); }
SDL_AudioDeviceID SDL_GetAudioStreamDevice(SDL_AudioStream *s) { return s ? 1 : 0; }
const char *SDL_GetAudioDeviceName(SDL_AudioDeviceID dev) { (void)dev; return "PS4 audio output"; }
bool SDL_GetAudioDeviceFormat(SDL_AudioDeviceID dev, SDL_AudioSpec *spec, int *frames) {
    (void)dev;
    *spec = (SDL_AudioSpec){SDL_AUDIO_S16LE, 2, PS4_AUDIO_RATE};
    if (frames) *frames = PS4_AUDIO_GRAIN;
    return true;
}
