// The PS4 build's entry. The desktop builds give the main thread 16 MiB of stack (tools/build_game.py); here the game
// (runtime/main.c, built with main renamed) starts on a thread of that size.
#include <pthread.h>
#include <arpa/inet.h>

int xcx_main(int argc, char **argv);

struct Start { int argc; char **argv; int result; };

static void *run(void *arg) {
    struct Start *s = arg;
    s->result = xcx_main(s->argc, s->argv);
    return NULL;
}

int main(int argc, char **argv) {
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
