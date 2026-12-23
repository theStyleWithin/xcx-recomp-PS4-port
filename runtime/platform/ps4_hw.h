// The PS4 calls under ps4_sdl.c: audio output, the controller. ps4_sdl_hw.c has them on the console,
// tests/ps4_sdl_test.c stands in for them on a PC.
#pragma once
#include <stdint.h>

#define PS4_AUDIO_RATE 48000
#define PS4_AUDIO_GRAIN 256   // frames per output call

int ps4_hw_audio_open(void);                             // 1 when the stereo output is open
void ps4_hw_audio_write(const int16_t *grain);           // PS4_AUDIO_GRAIN stereo frames; returns when queued

// Button bits, scePad's own.
enum {
    PS4_L3 = 0x2, PS4_R3 = 0x4, PS4_OPTIONS = 0x8, PS4_UP = 0x10, PS4_RIGHT = 0x20, PS4_DOWN = 0x40,
    PS4_LEFT = 0x80, PS4_L1 = 0x400, PS4_R1 = 0x800, PS4_TRIANGLE = 0x1000, PS4_CIRCLE = 0x2000,
    PS4_CROSS = 0x4000, PS4_SQUARE = 0x8000, PS4_TOUCH = 0x100000,
};
typedef struct {
    int connected;
    uint32_t buttons;
    uint8_t lx, ly, rx, ry, l2, r2;   // sticks rest near 128, y grows downward
    float accel[3], gyro[3];          // in G and radians per second
} Ps4Pad;

int ps4_hw_pad_open(void);                               // 1 when the first user's controller is open
void ps4_hw_pad_read(Ps4Pad *out);
void ps4_hw_pad_rumble(uint8_t large, uint8_t small_);
