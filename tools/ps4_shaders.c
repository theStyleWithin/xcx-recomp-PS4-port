// Translates a shader seed for the PS4 on a PC, where the console has no translator: the game's own preparation
// (runtime/gfx_shader.c) with the PS4 graphics chip's answers in place of a graphics card's. Built and run by
// tools/prepare_ps4_shaders.py, which puts it beside the translator.
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "cfg.h"
#include "gfx.h"
#include "host.h"
#include "platform/platform.h"
#include "sha256.h"

// What runtime/vk_caps.c finds on a base PS4 (Mesa RADV on its GCN chip): 64-bit floats, no storage offset
// alignment past 4 bytes, 64 lanes in every stage (a GCN chip has no 32), 8 sub-texel bits of gather bias. The game
// logs the translator identity at start; it has to match the one printed here.
#define PS4_FLOAT64 1
#define PS4_SBUF_ALIGN 0
#define PS4_LANES 64
#define PS4_GATHER_BITS 8

// ---- what gfx_shader.c calls of the rest of the runtime: settings from the environment only, the log to stdout
void rt_log(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    vprintf(fmt, ap);
    va_end(ap);
    putchar('\n');
}
void rt_fatal(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    vfprintf(stderr, fmt, ap);
    va_end(ap);
    fputc('\n', stderr);
    exit(1);
}
const char *cfg_get(const char *name) { return getenv(name); }
int cfg_bool(const char *name) { (void)name; return 0; }
int rt_knob(const char *name, const char *def) { (void)name; return strcmp(def, "0") != 0; }
const RtConfig *rt_config(void) {
    static RtConfig c;
    return &c;
}
void rt_sha256(const void *p, size_t n, uint8_t out[32]) { sha256(p, n, out); }
uint64_t perf_begin(void) { return 0; }
void perf_end(int kind, uint64_t t0) { (void)kind, (void)t0; }
int kern_core_away(void) { return 0; }
void kern_core_back(int *away) { (void)away; }
void rt_mods_shutdown(void) {}
void grass_bend_shader_swap(uint32_t **spirv, uint64_t *words) { (void)spirv, (void)words; }   // features of the game
void vk_hdr_shader_swap(uint32_t **spirv, uint64_t *words) { (void)spirv, (void)words; }       // that change pipelines

int main(int argc, char **argv) {
    if (argc != 2) return fprintf(stderr, "usage: %s SEED_DIR\n", argv[0]), 2;
    const uint32_t lanes[3] = {PS4_LANES, PS4_LANES, PS4_LANES};
    gfx_shader_set_host(PS4_FLOAT64, PS4_SBUF_ALIGN, lanes, PS4_GATHER_BITS);
    int cpus = (int)plat_cpu_count();
    return gfx_shader_prepare_seed(argv[1], cpus, cpus);
}
