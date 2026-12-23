// ps4_hw.h on the console: libSceAudioOut and libScePad. Nothing here has run on a PS4 yet.
#include <string.h>

#include <orbis/AudioOut.h>
#include <orbis/Pad.h>
#include <orbis/UserService.h>

#include "platform/ps4_hw.h"

static int audio_port = -1, pad_handle = -1;

static int32_t first_user(void) {
    static int32_t user = -1;
    if (user < 0) {
        sceUserServiceInitialize(NULL);   // fails harmlessly when something else did it
        if (sceUserServiceGetInitialUser(&user) < 0) user = -1;
    }
    return user;
}

int ps4_hw_audio_open(void) {
    if (audio_port >= 0) return 1;
    sceAudioOutInit();   // as above
    audio_port = sceAudioOutOpen(ORBIS_USER_SERVICE_USER_ID_SYSTEM, ORBIS_AUDIO_OUT_PORT_TYPE_MAIN, 0, PS4_AUDIO_GRAIN,
                                 PS4_AUDIO_RATE, ORBIS_AUDIO_OUT_PARAM_FORMAT_S16_STEREO);
    return audio_port >= 0;
}

void ps4_hw_audio_write(const int16_t *grain) { sceAudioOutOutput(audio_port, grain); }

int ps4_hw_pad_open(void) {
    if (pad_handle >= 0) return 1;
    int32_t user = first_user();
    if (user < 0 || scePadInit() < 0) return 0;
    pad_handle = scePadOpen(user, 0, 0, NULL);
    if (pad_handle < 0) return 0;
    // the OpenOrbis headers declare this one without its arguments
    ((int32_t (*)(int32_t, int))scePadSetMotionSensorState)(pad_handle, 1);
    return 1;
}

void ps4_hw_pad_read(Ps4Pad *out) {
    OrbisPadData d;
    memset(out, 0, sizeof *out);
    if (pad_handle < 0 || scePadReadState(pad_handle, &d) < 0 || !d.connected) return;
    out->connected = 1;
    out->buttons = d.buttons & 0x80000000u ? 0 : d.buttons;   // top bit: the system menu has the controller
    out->lx = d.leftStick.x, out->ly = d.leftStick.y, out->rx = d.rightStick.x, out->ry = d.rightStick.y;
    out->l2 = d.analogButtons.l2, out->r2 = d.analogButtons.r2;
    out->accel[0] = d.acell.x, out->accel[1] = d.acell.y, out->accel[2] = d.acell.z;
    out->gyro[0] = d.vel.x, out->gyro[1] = d.vel.y, out->gyro[2] = d.vel.z;
}

void ps4_hw_pad_rumble(uint8_t large, uint8_t small_) {
    OrbisPadVibeParam p = {large, small_};
    if (pad_handle >= 0) scePadSetVibration(pad_handle, &p);
}
