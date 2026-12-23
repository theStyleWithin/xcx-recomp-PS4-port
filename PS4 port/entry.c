// The PS4 build's entry. The desktop builds give the main thread 16 MiB of stack (tools/build_game.py); here the game
// (runtime/main.c, built with main renamed) starts on a thread of that size.
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <arpa/inet.h>

int xcx_main(int argc, char **argv);

struct Start { int argc; char **argv; int result; };

static void *run(void *arg) {
    struct Start *s = arg;
    s->result = xcx_main(s->argc, s->argv);
    return NULL;
}

// Shaders translated on a PC (tools/prepare_ps4_shaders.py) and packaged with the game: the cache is read from the
// package, under the identity of the translator that made it. Settings the player gave win.
static void packaged_shaders(void) {
    char id[65];
    FILE *f = fopen("/app0/shader-cache/translator.id", "r");
    if (!f) return;
    if (fread(id, 1, 64, f) == 64) {
        id[64] = 0;
        setenv("XCX_XLATE_ID", id, 0);
        setenv("XCX_SHADER_CACHE", "/app0/shader-cache", 0);
    }
    fclose(f);
}

int main(int argc, char **argv) {
    packaged_shaders();
    struct Start s = {argc, argv, 1};
    pthread_attr_t attr;
    pthread_t t;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 16u << 20);
    if (pthread_create(&t, &attr, run, &s)) return 1;
    pthread_join(t, NULL);
    return s.result;
}

// Symbols the official OpenOrbis release does not export. Nothing here allocates executable memory, so the JIT calls
// only need to fail.
int sceKernelJitCreateSharedMemory(const char *n, unsigned long len, int prot, int *fd) {
    (void)n, (void)len, (void)prot, (void)fd;
    return -1;
}
int sceKernelJitCreateAliasOfSharedMemory(int fd, int prot, int *alias) {
    (void)fd, (void)prot, (void)alias;
    return -1;
}
__attribute__((visibility("hidden"))) int __inet_aton(const char *s, struct in_addr *a) {
    return inet_pton(AF_INET, s, a) > 0;
}
