// PS4 implementation of platform.h, built with the OpenOrbis toolchain. Not yet run on a console.
// Kernel services come from libkernel (sceKernel*, pthreads). The toolchain's musl also has functions that make raw
// Linux system calls, which mean something else on this kernel, so none of those are used. Constants passed to the
// kernel are FreeBSD's, spelled out here because musl's headers carry Linux's values.
// Virtual memory is in ps4_vm.c. Not provided: child processes, thread interruption, crash and write-fault handlers,
// desktop actions.
#include "../mods.h"
#include <errno.h>
#include <limits.h>
#include <pthread.h>
#include <sched.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <wctype.h>

#include <orbis/libkernel.h>

#include "platform.h"
#include "ps4_pack.h"

int flock(int fd, int op);

enum { BSD_RDONLY = 0, BSD_WRONLY = 1, BSD_RDWR = 2, BSD_APPEND = 0x8, BSD_CREAT = 0x200, BSD_TRUNC = 0x400,
       BSD_EXCL = 0x800, BSD_DIRECTORY = 0x20000 };
enum { BSD_ENOENT = 2, BSD_EBUSY = 16, BSD_EEXIST = 17, BSD_ENOTDIR = 20, BSD_ENOTEMPTY = 66 };
enum { BSD_DT_DIR = 4, BSD_DT_LNK = 10 };

// ---- threads

struct PlatThread {
    pthread_t t;
    PlatThreadFn fn;
    void *arg;
    PlatEvent done;
    char name[32];
};

static struct { int32_t id; char name[32]; } thread_reg[PLAT_THREAD_REG];
static int32_t thread_reg_missed;
static int32_t next_tid;

uint32_t plat_thread_id(void) {
    static __thread uint32_t tid;
    if (!tid) tid = (uint32_t)plat_inc32(&next_tid);   // our own numbering: only needs to be unique
    return tid;
}

static void *thread_main(void *p) {
    PlatThread *t = p;
    int32_t id = (int32_t)plat_thread_id();
    int slot = -1;
    for (int i = 0; i < PLAT_THREAD_REG && slot < 0; i++)
        if (!plat_cas32(&thread_reg[i].id, -1, 0)) slot = i;
    if (slot >= 0) {
        snprintf(thread_reg[slot].name, sizeof thread_reg[slot].name, "%s", t->name);
        __atomic_store_n(&thread_reg[slot].id, id, __ATOMIC_RELEASE);
    } else {
        plat_inc32(&thread_reg_missed);
    }
    t->fn(t->arg);
    if (slot >= 0) __atomic_store_n(&thread_reg[slot].id, 0, __ATOMIC_RELEASE);
    else plat_dec32(&thread_reg_missed);
    plat_event_set(&t->done);
    return NULL;
}

PlatThread *plat_thread_new(PlatThreadFn fn, void *arg, const char *name) {
    return plat_thread_new_ex(fn, arg, name, 0);
}

PlatThread *plat_thread_new_ex(PlatThreadFn fn, void *arg, const char *name, size_t stack) {
    PlatThread *t = calloc(1, sizeof *t);
    if (!t) return NULL;
    t->fn = fn, t->arg = arg;
    plat_event_init(&t->done, 1, 0);
    if (name) snprintf(t->name, sizeof t->name, "%s", name);
    pthread_attr_t a;
    pthread_attr_init(&a);
    pthread_attr_setstacksize(&a, !stack ? PLAT_STACK_DEFAULT : stack < PLAT_STACK_MIN ? PLAT_STACK_MIN : stack);
    int e = pthread_create(&t->t, &a, thread_main, t);
    pthread_attr_destroy(&a);
    if (e) { free(t); return NULL; }
    return t;
}

int plat_thread_spawn(PlatThreadFn fn, void *arg, const char *name, size_t stack) {
    PlatThread *t = plat_thread_new_ex(fn, arg, name, stack);
    if (t) plat_thread_detach(t);
    return t != NULL;
}

void plat_thread_join(PlatThread *t) {
    pthread_join(t->t, NULL);
    free(t);
}

int plat_thread_join_ns(PlatThread *t, uint64_t ns) {
    if (!plat_event_wait_ns(&t->done, ns)) return 0;
    plat_thread_join(t);
    return 1;
}

// The thread still uses *t, so it stays allocated.
void plat_thread_detach(PlatThread *t) { pthread_detach(t->t); }

int plat_thread_stack(uint32_t tid, uintptr_t *frames, int max) { (void)tid, (void)frames, (void)max; return 0; }

// Affinity and priority are left to the console's scheduler until they have been measured there.
uint64_t plat_thread_affinity(PlatThread *t, uint64_t mask) { (void)t, (void)mask; return 0; }
uint32_t plat_thread_prefer_fast_cores(void) { return 0; }
void plat_power_full_speed(void) {}
uint32_t plat_cpu_count(void) { return 6; }   // the Jaguar cores a game gets; the system keeps the rest
int plat_cpu_cores(uint64_t *all, uint64_t *first) { *all = *first = 0x3f; return 6; }
int plat_process_affinity(uint64_t mask) { (void)mask; return 0; }
uint64_t plat_thread_cpu_ns(uint32_t tid) { (void)tid; return 0; }
uint64_t plat_thread_busy_ns(uint32_t tid) { (void)tid; return 0; }
void plat_thread_priority(int prio) { (void)prio; }
void plat_thread_set_priority(PlatThread *t, int prio) { (void)t, (void)prio; }
int plat_thread_priority_get(void) { return PLAT_PRIO_NORMAL; }
void plat_yield(void) { sched_yield(); }

PlatIntr *plat_intr_self(void) { return NULL; }   // kernel.c runs on without asynchronous preemption
void plat_intr_free(PlatIntr *t) { (void)t; }
int plat_intr_stop(PlatIntr *t, uint64_t *rip, uint64_t *rsp) { (void)t, (void)rip, (void)rsp; return 0; }
int plat_intr_resume(PlatIntr *t, uint64_t to) { (void)t, (void)to; return 0; }

// ---- time: the time stamp counter, which runs at a fixed rate on this CPU

uint64_t plat_counter(void) { return sceKernelReadTsc(); }
uint64_t plat_counter_hz(void) { return sceKernelGetTscFrequency(); }

uint64_t plat_now_ns(void) {
    static PlatScale s;
    if (!s.q && !s.f) s = plat_scale(1000000000u, plat_counter_hz());
    return plat_scaled(s, plat_counter());
}

void plat_timer_1ms(void) {}
void plat_wait_ns(uint64_t ns) { sceKernelUsleep((uint32_t)((ns + 999) / 1000)); }
void plat_sleep_ms(uint32_t ms) { sceKernelUsleep(ms * 1000u); }

#define PLAT_SPIN_NS 100000u
void plat_sleep_ns(uint64_t ns) {
    uint64_t end = plat_now_ns() + ns;
    if (ns > PLAT_SPIN_NS) plat_wait_ns(ns - PLAT_SPIN_NS);
    while (plat_now_ns() < end) sched_yield();
}

// ---- waiting on an address. There is no documented futex here, so a fixed table of mutex and condition variable
// pairs, picked by address, stands in. Unrelated words may share a pair: every wake wakes all of its sleepers, which
// check again.
enum { FUTEX_WAIT, FUTEX_WAKE };
#define BUCKETS 128
static struct { pthread_mutex_t m; pthread_cond_t c; } bucket[BUCKETS];

__attribute__((constructor(101))) static void buckets_init(void) {
    for (int i = 0; i < BUCKETS; i++) pthread_mutex_init(&bucket[i].m, NULL), pthread_cond_init(&bucket[i].c, NULL);
}

static long futex(volatile uint32_t *w, int op, uint32_t val, const struct timespec *ts) {
    unsigned b = (unsigned)(((uintptr_t)w >> 4) % BUCKETS);
    int e = 0;
    pthread_mutex_lock(&bucket[b].m);
    if (op == FUTEX_WAKE) {
        pthread_cond_broadcast(&bucket[b].c);
    } else if (__atomic_load_n(w, __ATOMIC_RELAXED) == val) {
        if (!ts) {
            pthread_cond_wait(&bucket[b].c, &bucket[b].m);
        } else {
            struct timespec at;
            clock_gettime(CLOCK_REALTIME, &at);
            at.tv_sec += ts->tv_sec, at.tv_nsec += ts->tv_nsec;
            if (at.tv_nsec >= 1000000000) at.tv_sec++, at.tv_nsec -= 1000000000;
            e = pthread_cond_timedwait(&bucket[b].c, &bucket[b].m, &at);
        }
    }
    pthread_mutex_unlock(&bucket[b].m);
    // pthreads here return FreeBSD's numbers (timed out: 60), and the callers compare with musl's
    if (e) { errno = e == 60 ? ETIMEDOUT : e; return -1; }
    return 0;
}

int plat_thread_list(uint32_t *ids, char (*names)[32], int max, int *unlisted) {
    if (unlisted) *unlisted = __atomic_load_n(&thread_reg_missed, __ATOMIC_RELAXED);
    int n = 0;
    for (int i = 0; i < PLAT_THREAD_REG && n < max; i++) {
        int32_t id = __atomic_load_n(&thread_reg[i].id, __ATOMIC_ACQUIRE);
        if (id <= 0) continue;
        ids[n] = (uint32_t)id;
        memcpy(names[n], thread_reg[i].name, 32);
        if (__atomic_load_n(&thread_reg[i].id, __ATOMIC_ACQUIRE) != id) continue;   // ended and the slot retaken
        names[n][31] = 0;
        n++;
    }
    return n;
}


// ---- fibers: a stack switch of our own. glibc's swapcontext saves and restores the signal mask with a system call
// on every switch, and the game switches fibers often. fiber_swap saves the callee-saved registers, the MXCSR and the
// x87 control word on the current stack, stores the stack pointer in *save and loads the other one. A new fiber's
// stack is laid out as fiber_swap leaves one, returning into fiber_entry, which calls fn(arg) (r12 and r13).
void ps4_mem_free(void *p, size_t n);   // ps4_vm.c

struct PlatFiber {
    void *sp;
    void *stack;   // mapped stack (NULL for a thread's own context)
    size_t size;
};

void plat_fiber_swap(void **save, void *load);
void plat_fiber_entry(void);
__asm__(".text\n"
        ".globl plat_fiber_swap\n"
        ".type plat_fiber_swap, @function\n"
        ".p2align 4\n"
        "plat_fiber_swap:\n"
        "    .cfi_startproc\n"
        "    pushq %rbp\n"
        "    pushq %rbx\n"
        "    pushq %r12\n"
        "    pushq %r13\n"
        "    pushq %r14\n"
        "    pushq %r15\n"
        "    subq $16, %rsp\n"
        "    stmxcsr 8(%rsp)\n"
        "    fnstcw (%rsp)\n"
        "    movq %rsp, (%rdi)\n"
        "    movq %rsi, %rsp\n"
        "    fldcw (%rsp)\n"
        "    ldmxcsr 8(%rsp)\n"
        "    addq $16, %rsp\n"
        "    popq %r15\n"
        "    popq %r14\n"
        "    popq %r13\n"
        "    popq %r12\n"
        "    popq %rbx\n"
        "    popq %rbp\n"
        "    ret\n"
        "    .cfi_endproc\n"
        ".size plat_fiber_swap, .-plat_fiber_swap\n"
        ".globl plat_fiber_entry\n"
        ".type plat_fiber_entry, @function\n"
        ".p2align 4\n"
        "plat_fiber_entry:\n"
        "    movq %r13, %rdi\n"
        "    callq *%r12\n"
        "    ud2\n"
        ".size plat_fiber_entry, .-plat_fiber_entry\n");

static __thread PlatFiber *fiber_cur;
static __thread PlatFiber fiber_own;

PlatFiber *plat_fiber_self(void) {
    fiber_own = (PlatFiber){0};
    fiber_cur = &fiber_own;
    return &fiber_own;
}

void plat_fiber_unself(void) { fiber_cur = NULL; }

PlatFiber *plat_fiber_new(size_t stack, void (*fn)(void *arg), void *arg) {
    PlatFiber *f = calloc(1, sizeof *f);
    if (!f) return NULL;
    // Committed in full: there is no demand paging to rely on. No guard page yet.
    void *m = plat_mem_alloc(stack);
    if (!m) {
        free(f);
        return NULL;
    }
    f->stack = m, f->size = stack;
    uint64_t *top = (uint64_t *)(((uintptr_t)m + stack) & ~(uintptr_t)15);
    // fiber_entry starts with the stack pointer 16-aligned as its call needs, so fn enters as the ABI says: code the
    // compiler built for an aligned stack (vmovaps on a stack slot) faults otherwise.
    uint64_t *sp = top - 11;   // fpu state (2 words), r15, r14, r13, r12, rbx, rbp, return address, 2 words of padding
    sp[0] = 0x037f;            // x87 control word: the default
    sp[1] = 0x1f80;            // MXCSR: the default
    sp[2] = sp[3] = 0;         // r15, r14
    sp[4] = (uint64_t)(uintptr_t)arg;   // r13
    sp[5] = (uint64_t)(uintptr_t)fn;    // r12
    sp[6] = sp[7] = 0;         // rbx, rbp
    sp[8] = (uint64_t)(uintptr_t)plat_fiber_entry;
    sp[9] = sp[10] = 0;
    f->sp = sp;
    return f;
}

void plat_fiber_switch(PlatFiber *to) {
    PlatFiber *from = fiber_cur;
    fiber_cur = to;   // on this thread; the switch back into from sets it on whichever thread that is
    plat_fiber_swap(&from->sp, to->sp);
}

void plat_fiber_free(PlatFiber *f) {
    if (!f) return;
    if (f->stack) ps4_mem_free(f->stack, f->size);
    free(f);
}

// ---- locks: a reader-writer lock in one 32-bit word, zero when free.
// bit 31: a writer holds it; bit 30: some thread sleeps on the word; bits 0-29: readers holding it.
// A thread that cannot take the lock sets the sleeper bit and waits on the futex; every release that finds the bit
// clears it and wakes all sleepers, which retry (and set it again if they still cannot get in). Readers do not enter
// while the sleeper bit is set, so a waiting writer is not starved by a stream of readers.

#define LK_W 0x80000000u
#define LK_S 0x40000000u
#define LK_R 0x3fffffffu
#define LK_SPINS 64

static inline volatile uint32_t *lk(PlatMutex *m) { return (volatile uint32_t *)&m->p; }

// Sets the sleeper bit on s and sleeps while the word still equals the result.
static void lk_sleep(volatile uint32_t *w, uint32_t s) {
    if (!(s & LK_S) && !__atomic_compare_exchange_n(w, &s, s | LK_S, 0, __ATOMIC_RELAXED, __ATOMIC_RELAXED)) return;
    futex(w, FUTEX_WAIT, s | LK_S, NULL);
}

static void lk_wake(volatile uint32_t *w) {
    __atomic_fetch_and(w, ~LK_S, __ATOMIC_RELAXED);
    futex(w, FUTEX_WAKE, INT_MAX, NULL);
}

void plat_mutex_init(PlatMutex *m) { m->p = 0; }

int plat_mutex_trylock(PlatMutex *m) {
    volatile uint32_t *w = lk(m);
    uint32_t s = __atomic_load_n(w, __ATOMIC_RELAXED);
    while (!(s & (LK_W | LK_R)))
        if (__atomic_compare_exchange_n(w, &s, s | LK_W, 1, __ATOMIC_ACQUIRE, __ATOMIC_RELAXED)) return 1;
    return 0;
}

void plat_mutex_lock(PlatMutex *m) {
    volatile uint32_t *w = lk(m);
    for (int spin = 0;; spin++) {
        uint32_t s = __atomic_load_n(w, __ATOMIC_RELAXED);
        if (!(s & (LK_W | LK_R))) {
            if (__atomic_compare_exchange_n(w, &s, s | LK_W, 1, __ATOMIC_ACQUIRE, __ATOMIC_RELAXED)) return;
            continue;
        }
        if (spin < LK_SPINS) plat_pause();
        else lk_sleep(w, s);
    }
}

void plat_mutex_unlock(PlatMutex *m) {
    volatile uint32_t *w = lk(m);
    uint32_t s = __atomic_fetch_and(w, ~LK_W, __ATOMIC_RELEASE);
    if (s & LK_S) lk_wake(w);
}

int plat_mutex_trylock_shared(PlatMutex *m) {
    volatile uint32_t *w = lk(m);
    uint32_t s = __atomic_load_n(w, __ATOMIC_RELAXED);
    while (!(s & (LK_W | LK_S)))
        if (__atomic_compare_exchange_n(w, &s, s + 1, 1, __ATOMIC_ACQUIRE, __ATOMIC_RELAXED)) return 1;
    return 0;
}

void plat_mutex_lock_shared(PlatMutex *m) {
    volatile uint32_t *w = lk(m);
    for (int spin = 0;; spin++) {
        uint32_t s = __atomic_load_n(w, __ATOMIC_RELAXED);
        if (!(s & (LK_W | LK_S))) {
            if (__atomic_compare_exchange_n(w, &s, s + 1, 1, __ATOMIC_ACQUIRE, __ATOMIC_RELAXED)) return;
            continue;
        }
        if (spin < LK_SPINS) plat_pause();
        else lk_sleep(w, s);
    }
}

void plat_mutex_unlock_shared(PlatMutex *m) {
    volatile uint32_t *w = lk(m);
    uint32_t s = __atomic_sub_fetch(w, 1, __ATOMIC_RELEASE);
    if (!(s & LK_R) && (s & LK_S)) lk_wake(w);
}

// ---- condition variables: a sequence number in the first 32 bits. A waiter reads it before releasing the lock and
// sleeps only while it is unchanged, so a signal between the release and the sleep is not lost.

static inline volatile uint32_t *cv(PlatCond *c) { return (volatile uint32_t *)&c->p; }

void plat_cond_init(PlatCond *c) { c->p = 0; }

void plat_cond_wait(PlatCond *c, PlatMutex *m) {
    uint32_t seq = __atomic_load_n(cv(c), __ATOMIC_RELAXED);
    plat_mutex_unlock(m);
    futex(cv(c), FUTEX_WAIT, seq, NULL);
    plat_mutex_lock(m);
}

int plat_cond_wait_ns(PlatCond *c, PlatMutex *m, uint64_t ns) {
    uint32_t seq = __atomic_load_n(cv(c), __ATOMIC_RELAXED);
    struct timespec ts = {(time_t)(ns / 1000000000u), (long)(ns % 1000000000u)};
    plat_mutex_unlock(m);
    long r = futex(cv(c), FUTEX_WAIT, seq, &ts);
    int timed_out = r == -1 && errno == ETIMEDOUT;
    plat_mutex_lock(m);
    return !timed_out;
}

void plat_cond_signal(PlatCond *c) {
    __atomic_add_fetch(cv(c), 1, __ATOMIC_RELEASE);
    futex(cv(c), FUTEX_WAKE, 1, NULL);
}

void plat_cond_broadcast(PlatCond *c) {
    __atomic_add_fetch(cv(c), 1, __ATOMIC_RELEASE);
    futex(cv(c), FUTEX_WAKE, INT_MAX, NULL);
}

// ---- files

static int stat_of(const char *path, OrbisKernelStat *st) { return sceKernelStat(path, st) == 0; }
#define IS_DIR(st) (((st).st_mode & 0170000) == 0040000)
#define IS_REG(st) (((st).st_mode & 0170000) == 0100000)
static int64_t mtime_of(const OrbisKernelStat *st) {
    return (int64_t)st->st_mtim.tv_sec * 1000000000 + st->st_mtim.tv_nsec;
}

int plat_file_exists(const char *path) { OrbisKernelStat st; return stat_of(path, &st) && !IS_DIR(st); }
int plat_dir_exists(const char *path) { OrbisKernelStat st; return stat_of(path, &st) && IS_DIR(st); }

// A title has no working folder of its own: relative paths are in the game's data folder.
#define DATA_DIR "/data/xcx"
int plat_full_path(const char *path, char *out, size_t cap) {
    return snprintf(out, cap, path[0] == '/' ? "%s%s" : DATA_DIR "/%s%s", path, "") < (int)cap;
}

void plat_file_mkdir_p(const char *path) {
    char tmp[PLAT_PATH_MAX];
    if (snprintf(tmp, sizeof tmp, "%s", path) >= (int)sizeof tmp) return;
    for (char *p = tmp + 1; *p; p++)
        if (*p == '/' || *p == '\\') {
            char c = *p;
            *p = 0;
            sceKernelMkdir(tmp, 0755);
            *p = c;
        }
    sceKernelMkdir(tmp, 0755);
}

static int write_all(int fd, const void *data, size_t n) {
    const uint8_t *p = data;
    while (n) {
        ssize_t k = (ssize_t)sceKernelWrite(fd, p, n);
        if (k <= 0) return 0;
        p += k, n -= (size_t)k;
    }
    return 1;
}

// The package's shader cache is one file (platform/ps4_pack.h); its files are those named by a key.
#define PACKAGED_DIR "/app0/shader-cache/"
static PackIndex packaged;
static PlatOnce packaged_once;
static long packaged_pread(int fd, void *buf, unsigned long n, long long off) {
    return (long)sceKernelPread(fd, buf, n, (off_t)off);
}
static void packaged_open(void *arg) {
    (void)arg;
    pack_index(&packaged, packaged_pread, sceKernelOpen(PACKAGED_DIR "shaders.pack", BSD_RDONLY, 0));
}

uint8_t *plat_file_read(const char *path, uint64_t *size) {
    const char *name = path + sizeof PACKAGED_DIR - 1;
    if (!strncmp(path, PACKAGED_DIR, sizeof PACKAGED_DIR - 1) && strlen(name) >= 64) {
        plat_once(&packaged_once, packaged_open, NULL);
        return pack_file(&packaged, packaged_pread, name, size);
    }
    int fd = sceKernelOpen(path, BSD_RDONLY, 0);
    if (fd < 0) return NULL;
    OrbisKernelStat st;
    uint8_t *buf = NULL;
    if (sceKernelFstat(fd, &st) == 0 && IS_REG(st) && st.st_size > 0 && st.st_size < (1ll << 30)) {
        buf = malloc((size_t)st.st_size + 1);
        size_t got = 0;
        while (buf && got < (size_t)st.st_size) {
            ssize_t k = (ssize_t)sceKernelRead(fd, buf + got, (size_t)st.st_size - got);
            if (k <= 0) break;
            got += (size_t)k;
        }
        if (buf && got != (size_t)st.st_size) free(buf), buf = NULL;
        if (buf) buf[got] = 0, *size = got;
    }
    sceKernelClose(fd);
    return buf;
}

static int write_new(const char *path, const void *data, size_t n, int sync) {
    int fd = sceKernelOpen(path, BSD_WRONLY | BSD_CREAT | BSD_TRUNC, 0644);
    if (fd < 0) return 0;
    int ok = write_all(fd, data, n) && (!sync || sceKernelFsync(fd) == 0);
    return sceKernelClose(fd) == 0 && ok;
}

int plat_file_write(const char *path, const void *data, size_t n) { return write_new(path, data, n, 0); }
int plat_file_replace(const char *from, const char *to) { return sceKernelRename(from, to) == 0; }

static int write_via_tmp(const char *path, const void *data, size_t n, int sync) {
    char tmp[PLAT_PATH_MAX + 48];
    int len = snprintf(tmp, sizeof tmp, "%s.%u.tmp", path, plat_thread_id());
    if (len < 0 || len >= (int)sizeof tmp) return 0;
    if (write_new(tmp, data, n, sync) && sceKernelRename(tmp, path) == 0) return 1;
    sceKernelUnlink(tmp);
    return 0;
}
int plat_file_write_atomic(const char *path, const void *data, size_t n) { return write_via_tmp(path, data, n, 1); }
int plat_file_write_shared(const char *path, const void *data, size_t n) { return write_via_tmp(path, data, n, 0); }

int plat_file_flush(const char *path) {
    int fd = sceKernelOpen(path, BSD_WRONLY, 0);
    if (fd < 0) return 0;
    int ok = sceKernelFsync(fd) == 0;
    sceKernelClose(fd);
    return ok;
}

int plat_file_sync(FILE *f) { return !fflush(f) && sceKernelFsync(fileno(f)) == 0; }
void plat_file_delete(const char *path) { sceKernelUnlink(path); }
int plat_file_truncate(const char *path, uint64_t size) { return sceKernelTruncate(path, (off_t)size) == 0; }
int64_t plat_file_size(const char *path) { OrbisKernelStat st; return stat_of(path, &st) ? (int64_t)st.st_size : -1; }

int plat_file_stat(const char *path, int64_t *size, int64_t *mtime_ns) {
    OrbisKernelStat st;
    if (!stat_of(path, &st)) return 0;
    *size = (int64_t)st.st_size, *mtime_ns = mtime_of(&st);
    return 1;
}

int plat_file_identity(const char *path, uint64_t id[4]) { (void)path, (void)id; return 0; }
int plat_file_set_readonly(const char *path, int on) { (void)path, (void)on; return 0; }

// PlatFile and PlatAppend are the descriptor + 1, so descriptor 0 is not NULL.
static int fd_of(const void *f) { return (int)(intptr_t)f - 1; }
static void *file_of(int fd) { return fd < 0 ? NULL : (void *)(intptr_t)(fd + 1); }

PlatAppend *plat_append_open(const char *path) {
    return file_of(sceKernelOpen(path, BSD_WRONLY | BSD_CREAT | BSD_TRUNC | BSD_APPEND, 0644));
}
void plat_append_close(PlatAppend *f) { if (f) sceKernelClose(fd_of(f)); }
int plat_append_write(PlatAppend *f, const void *data, size_t n) {
    return (ssize_t)sceKernelWrite(fd_of(f), data, n) == (ssize_t)n;
}

// The kernel's directory records (FreeBSD's struct dirent).
typedef struct { uint32_t ino; uint16_t reclen; uint8_t type, namlen; char name[256]; } BsdDirent;
#define DIR_BUF 65536

// cb per entry but "." and ".."; 0 or the kernel's error.
static int each_entry(const char *dir, int (*cb)(const BsdDirent *e, void *ctx), void *ctx) {
    int fd = sceKernelOpen(dir, BSD_RDONLY | BSD_DIRECTORY, 0);
    if (fd < 0) return fd;
    char *buf = malloc(DIR_BUF);
    int k = 0, more = buf != NULL;
    while (more && (k = sceKernelGetdents(fd, buf, DIR_BUF)) > 0)
        for (int o = 0; more && o < k;) {
            const BsdDirent *e = (const BsdDirent *)(buf + o);
            if (!e->reclen) break;
            o += e->reclen;
            if (!e->ino || !strcmp(e->name, ".") || !strcmp(e->name, "..")) continue;
            more = cb(e, ctx);
        }
    free(buf);
    sceKernelClose(fd);
    return !buf ? (int)0x8002000c : k < 0 ? k : 0;
}

typedef struct { const char *ext; int (*cb)(const char *name, void *ctx); void *ctx; } ListExt;
static int list_ext(const BsdDirent *e, void *p) {
    ListExt *l = p;
    size_t n = strlen(e->name), el = strlen(l->ext);
    if (n < el || strcmp(e->name + n - el, l->ext) || e->name[0] == '.') return 1;
    return l->cb(e->name, l->ctx);
}
int plat_file_list(const char *dir, const char *ext, int (*cb)(const char *name, void *ctx), void *ctx) {
    ListExt l = {ext, cb, ctx};
    return each_entry(dir, list_ext, &l) == 0;
}

PlatFile *plat_file_open(const char *path) { return file_of(sceKernelOpen(path, BSD_RDONLY, 0)); }
PlatFile *plat_file_open_unbuffered(const char *path) { return plat_file_open(path); }
PlatFile *plat_file_open_shared(const char *path) { return plat_file_open(path); }
PlatFile *plat_file_open_live(const char *path) { return plat_file_open(path); }
void plat_file_close(PlatFile *f) { if (f) sceKernelClose(fd_of(f)); }

int64_t plat_file_pread(PlatFile *f, void *buf, uint32_t n, uint64_t off) {
    ssize_t k = (ssize_t)sceKernelPread(fd_of(f), buf, n, (off_t)off);
    return k >= 0 ? k : -1;
}

int plat_file_id(PlatFile *f, PlatFileId *out) {
    OrbisKernelStat st;
    if (sceKernelFstat(fd_of(f), &st)) return 0;
    *out = (PlatFileId){(uint64_t)st.st_dev, (uint64_t)st.st_ino, (uint64_t)st.st_size, (uint64_t)mtime_of(&st),
                        (uint64_t)st.st_ctim.tv_sec * 1000000000u + (uint64_t)st.st_ctim.tv_nsec};
    return 1;
}

// No file mapping: a small file is read into memory that is kept; a large one reports failure.
const void *plat_file_map(PlatFile *f) {
    OrbisKernelStat st;
    if (sceKernelFstat(fd_of(f), &st) || st.st_size <= 0 || st.st_size > (64 << 20)) return NULL;
    uint8_t *v = plat_mem_alloc((size_t)st.st_size);
    for (int64_t got = 0; v && got < st.st_size;) {
        int64_t k = plat_file_pread(f, v + got, (uint32_t)(st.st_size - got), (uint64_t)got);
        if (k <= 0) return NULL;
        got += k;
    }
    return v;
}

// ---- the host file system under the game's save data

static _Thread_local unsigned fs_os_error;
unsigned plat_fs_os_error(void) { return fs_os_error; }

static int fs_err(int code) {
    int e = code & 0xffff;
    fs_os_error = (unsigned)e;
    return e == BSD_ENOENT || e == BSD_ENOTDIR ? PLAT_FS_NOT_FOUND : e == BSD_EEXIST ? PLAT_FS_EXISTS
         : e == BSD_ENOTEMPTY ? PLAT_FS_NOT_EMPTY : e == BSD_EBUSY ? PLAT_FS_BUSY : PLAT_FS_ERROR;
}
static int fs_ret(int r) { return r < 0 ? fs_err(r) : PLAT_FS_OK; }

int plat_fs_kind(const char *path) {
    OrbisKernelStat st;
    return !stat_of(path, &st) ? PLAT_FS_MISSING : IS_DIR(st) ? PLAT_FS_DIR : PLAT_FS_FILE;
}
int plat_fs_mkdir(const char *path) { return fs_ret(sceKernelMkdir(path, 0755)); }
int plat_fs_rmdir(const char *path) { return fs_ret(sceKernelRmdir(path)); }
int plat_fs_unlink(const char *path) { return fs_ret(sceKernelUnlink(path)); }
// Never replaces. The check and the rename are two steps; the save folders are this process's own.
int plat_fs_rename(const char *from, const char *to, int durable) {
    (void)durable;
    if (plat_fs_kind(to) != PLAT_FS_MISSING) return PLAT_FS_EXISTS;
    return fs_ret(sceKernelRename(from, to));
}
int plat_fs_replace(const char *from, const char *to) { return fs_ret(sceKernelRename(from, to)); }
int plat_fs_link(const char *existing, const char *path) { (void)existing, (void)path; return PLAT_FS_ERROR; }
int plat_fs_links(const char *path) { (void)path; return 0; }
void plat_fs_sync_dir(const char *path) {
    int fd = sceKernelOpen(path, BSD_RDONLY | BSD_DIRECTORY, 0);
    if (fd >= 0) sceKernelFsync(fd), sceKernelClose(fd);
}

typedef struct {
    const char *dir;
    int (*cb)(const char *name, int kind, uint64_t size, void *ctx);
    int (*cb_stat)(const char *name, int kind, uint64_t size, int64_t mtime_ns, void *ctx);
    void *ctx;
} FsList;
static int fs_entry(const BsdDirent *e, void *p) {
    FsList *l = p;
    char path[PLAT_PATH_MAX];
    OrbisKernelStat st;
    if (snprintf(path, sizeof path, "%s/%s", l->dir, e->name) >= (int)sizeof path || !stat_of(path, &st)) return 1;
    int kind = e->type == BSD_DT_LNK ? PLAT_FS_LINK : e->type == BSD_DT_DIR ? PLAT_FS_DIR : PLAT_FS_FILE;
    uint64_t size = kind == PLAT_FS_FILE ? (uint64_t)st.st_size : 0;
    return l->cb ? l->cb(e->name, kind, size, l->ctx) : l->cb_stat(e->name, kind, size, mtime_of(&st), l->ctx);
}
int plat_fs_list(const char *dir, int (*cb)(const char *name, int kind, uint64_t size, void *ctx), void *ctx) {
    FsList l = {dir, cb, NULL, ctx};
    return fs_ret(each_entry(dir, fs_entry, &l));
}
int plat_fs_list_stat(const char *dir, int (*cb)(const char *name, int kind, uint64_t size, int64_t mtime_ns, void *ctx),
                      void *ctx) {
    FsList l = {dir, NULL, cb, ctx};
    return fs_ret(each_entry(dir, fs_entry, &l));
}

int64_t plat_open_files_max(void) { return 256; }   // a guess, on the low side

PlatFile *plat_fs_open(const char *path, int write, int *err) {
    OrbisKernelStat st;
    int fd = sceKernelOpen(path, write ? BSD_RDWR : BSD_RDONLY, 0);
    if (fd >= 0 && (sceKernelFstat(fd, &st) || !IS_REG(st))) sceKernelClose(fd), fd = (int)(0x80020000u | BSD_ENOENT);
    if (fd < 0 && err) *err = fs_err(fd);
    return file_of(fd);
}
PlatFile *plat_fs_create(const char *path, int *err) {
    int fd = sceKernelOpen(path, BSD_WRONLY | BSD_CREAT | BSD_EXCL, 0644);
    if (fd < 0 && err) *err = fs_err(fd);
    return file_of(fd);
}
int64_t plat_file_pwrite(PlatFile *f, const void *buf, uint32_t n, uint64_t off) {
    ssize_t k = (ssize_t)sceKernelPwrite(fd_of(f), buf, n, (off_t)off);
    return k >= 0 ? k : -1;
}
int plat_file_set_size(PlatFile *f, uint64_t size) { return fs_ret(sceKernelFtruncate(fd_of(f), (off_t)size)); }
int plat_file_fsync(PlatFile *f) { return sceKernelFsync(fd_of(f)) == 0; }

int plat_file_lock(PlatFile *f, uint32_t timeout_ms) {
    uint64_t until = plat_now_ms() + timeout_ms;
    while (flock(fd_of(f), 2 | 4)) {   // LOCK_EX | LOCK_NB
        if (plat_now_ms() >= until) return PLAT_LOCK_TIMEOUT;
        plat_sleep_ms(1);
    }
    return PLAT_LOCK_OK;
}
void plat_file_unlock(PlatFile *f) { flock(fd_of(f), 8); }

int64_t plat_disk_free(const char *path) { (void)path; return -1; }
int plat_temp_dir(char *out, size_t cap) { return snprintf(out, cap, DATA_DIR "/tmp") < (int)cap; }
// The installed app (/app0) is read-only, and the runtime keeps its logs, settings, profile and caches beside its
// executable: it is told that the executable is in DATA_DIR.
int plat_exe_path(char *out, size_t cap) { return snprintf(out, cap, DATA_DIR "/eboot.bin") < (int)cap; }
uintptr_t plat_exe_base(void) { return 0; }
int plat_module_of(uintptr_t addr, char *name, size_t cap, uintptr_t *base) {
    (void)addr, (void)name, (void)cap, (void)base;
    return 0;
}

// ---- crashes: no handler yet, so plat_crash_hook's function is never called.
void plat_crash_hook(void (*fn)(const PlatCrash *c)) { (void)fn; }
int plat_backtrace(uintptr_t *frames, int max, int skip) { (void)frames, (void)max, (void)skip; return 0; }
int plat_crash_records(uint32_t pid, int64_t from, int64_t to, void (*line)(const char *text, void *ctx), void *ctx) {
    (void)pid, (void)from, (void)to, (void)line, (void)ctx;
    return -1;
}

void *plat_aligned_alloc(size_t size, size_t align) {
    void *p = NULL;
    return posix_memalign(&p, align < sizeof(void *) ? sizeof(void *) : align, size) ? NULL : p;
}
void plat_aligned_free(void *p) { free(p); }

// ---- process. A title cannot start programs, so there are no restarts, copies or helpers.
_Noreturn void plat_reexec(void) {
    fprintf(stderr, "FATAL: a restart was asked for, which a PS4 title cannot do\n");
    plat_exit(70);
}
int plat_start_copy(const char *set, const char *const *drop) { (void)set, (void)drop; return 0; }
int plat_wait_process_exit(uint32_t pid, uint32_t ms) { (void)pid, (void)ms; return 1; }
int64_t plat_process_start_time(uint32_t pid) { (void)pid; return -1; }
int plat_run_self(const char *env_name, const char *env_value, char *out, size_t cap, uint32_t timeout_ms) {
    (void)env_name, (void)env_value, (void)timeout_ms;
    if (cap) out[0] = 0;
    return -1;
}
int plat_start_detached(const char *exe, const char *const *args, const char *cwd) {
    (void)exe, (void)args, (void)cwd;
    return 0;
}
PlatProc *plat_proc_start(const char *exe, const char *const *args, const char *cwd, int low) {
    (void)exe, (void)args, (void)cwd, (void)low;
    return NULL;
}
int plat_proc_done(PlatProc *p, int *code) { (void)p; if (code) *code = -1; return 1; }
void plat_proc_free(PlatProc *p) { (void)p; }
PlatChild *plat_child_start(const char *exe, const char *arg, uint32_t *err) {
    (void)exe, (void)arg;
    if (err) *err = 0;
    return NULL;
}
void plat_child_stop(PlatChild *c) { (void)c; }
void plat_child_lower(PlatChild *c) { (void)c; }
int plat_child_lowers(void) { return 0; }
int plat_child_write(PlatChild *c, const void *data, size_t n) { (void)c, (void)data, (void)n; return 0; }
long plat_child_read(PlatChild *c, void *buf, size_t cap) { (void)c, (void)buf, (void)cap; return -1; }
PlatIpc *plat_ipc_connect(const char *name) { (void)name; return NULL; }
int plat_ipc_write(PlatIpc *c, const void *buf, size_t n) { (void)c, (void)buf, (void)n; return 0; }
int64_t plat_ipc_read(PlatIpc *c, void *buf, size_t cap) { (void)c, (void)buf, (void)cap; return -1; }
void plat_ipc_close(PlatIpc *c) { (void)c; }

static void (*volatile exit_hook)(void);
void plat_exit_hook_run(void) {
    void (*hook)(void) = exit_hook;
    if (hook) hook();
}
void plat_exit_hook(void (*fn)(void)) { exit_hook = fn; }
void plat_exit(int code) {
    if (!code) rt_mods_shutdown();
    plat_exit_hook_run();
    fflush(stdout);
    fflush(stderr);
    _exit(code);
}
int plat_setenv(const char *name, const char *value) {
    return (value ? setenv(name, value, 1) : unsetenv(name)) == 0;
}
size_t plat_getenv(const char *name, char *out, size_t cap) {
    const char *v = getenv(name);
    size_t n = v ? strlen(v) : 0;
    if (!n || n >= cap) return 0;
    memcpy(out, v, n + 1);
    return n;
}
uint32_t plat_process_id(void) { return (uint32_t)getpid(); }
void plat_fail_fast(void) { abort(); }
void plat_kill_self(void) { abort(); }

uint64_t plat_process_cpu_ns(void) { return 0; }
uint64_t plat_process_uptime_ns(void) { return sceKernelGetProcessTime() * 1000u; }
uint64_t plat_unix_time_ns(void) {
    struct timespec t;
    clock_gettime(CLOCK_REALTIME, &t);
    return (uint64_t)t.tv_sec * 1000000000u + (uint64_t)t.tv_nsec;
}
void plat_local_time(struct tm *out) { time_t t = time(NULL); localtime_r(&t, out); }
#define PLAT_TIME_MAX 32535215999ll
int plat_localtime(int64_t unix_s, struct tm *out) {
    time_t t = (time_t)unix_s;
    return unix_s >= 0 && unix_s <= PLAT_TIME_MAX && localtime_r(&t, out) != NULL;
}
int plat_gmtime(int64_t unix_s, struct tm *out) {
    time_t t = (time_t)unix_s;
    return unix_s >= 0 && unix_s <= PLAT_TIME_MAX && gmtime_r(&t, out) != NULL;
}
long plat_tz_west(void) { tzset(); return timezone; }

int plat_random(void *out, size_t n) {
    int fd = sceKernelOpen("/dev/urandom", BSD_RDONLY, 0);
    if (fd < 0) return 0;
    uint8_t *p = out;
    while (n) {
        ssize_t k = (ssize_t)sceKernelRead(fd, p, n);
        if (k <= 0) break;
        p += k, n -= (size_t)k;
    }
    sceKernelClose(fd);
    return !n;
}

int plat_open_folder(const char *path) { (void)path; return 0; }
int plat_open_url(const char *url) { (void)url; return 0; }
void *plat_lib_open(const char *name) { (void)name; return NULL; }
void *plat_lib_sym(void *lib, const char *name) { (void)lib, (void)name; return NULL; }
void plat_lib_close(void *lib) { (void)lib; }

void plat_identity(PlatIdentity *o) { memset(o, 0, sizeof *o); }
uint32_t plat_char_lower(uint32_t cp) { return cp < 0x80 ? (cp >= 'A' && cp <= 'Z' ? cp + 32 : cp) : (uint32_t)towlower((wint_t)cp); }
const char *plat_ui_language(void) { return ""; }
const char *plat_user_locale(void) { return ""; }
int plat_font_path(const char *lang, char *out, size_t cap) { (void)lang, (void)out, (void)cap; return 0; }
int plat_os_version(char *out, size_t cap) { return snprintf(out, cap, "PS4") < (int)cap; }
int plat_stderr_path(char *out, size_t cap) { (void)out, (void)cap; return 0; }

// ---- machine load: not read
struct PlatLoad { int unused; };
PlatLoad *plat_load_open(const uint8_t *gpu_luid) { (void)gpu_luid; return calloc(1, sizeof(PlatLoad)); }
void plat_load_close(PlatLoad *l) { free(l); }
void plat_cpu_load(PlatLoad *l, float *total_pct, float *proc_pct, float *temp_c) {
    (void)l;
    *total_pct = *proc_pct = *temp_c = -1;
}
void plat_gpu_load(PlatLoad *l, float *load_pct, float *game_pct, float *vram_used_mb) {
    (void)l;
    *load_pct = *game_pct = *vram_used_mb = -1;
}
uint64_t plat_memory_available(uint64_t *commit) {
    off_t at = 0;
    size_t size = 0;
    if (sceKernelAvailableDirectMemorySize(0, (off_t)sceKernelGetDirectMemorySize(), 0x4000, (off_t)(uintptr_t)&at,
                                           (size_t)(uintptr_t)&size))
        size = 0;
    return *commit = size;
}
void plat_mem_info(float *used_mb, float *total_mb, float *proc_mb) {
    *used_mb = *proc_mb = -1;
    *total_mb = (float)(sceKernelGetDirectMemorySize() >> 20);
}
void plat_process_memory(uint64_t *resident, uint64_t *private_bytes) { *resident = *private_bytes = 0; }
