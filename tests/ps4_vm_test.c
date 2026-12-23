// runtime/platform/ps4_vm.c on a PC: its 16 KiB page bookkeeping over mmap stand-ins that refuse anything a PS4 would.
//   clang -std=gnu11 -Wall -I runtime tests/ps4_vm_test.c runtime/platform/ps4_vm.c -o build/ps4_vm_test
#define _GNU_SOURCE
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>

#include "platform/platform.h"
#include "platform/ps4_vm.h"

void plat_mutex_lock(PlatMutex *m) { (void)m; }   // one thread
void plat_mutex_unlock(PlatMutex *m) { (void)m; }

static int64_t next_phys = PS4_PAGE, live;        // bytes of "physical" memory held
#define ALIGNED(a, n) assert(!((a) % PS4_PAGE) && !((n) % PS4_PAGE) && (n))
static int host_prot(int p) { return p == PLAT_PROT_RW ? PROT_READ | PROT_WRITE : p == PLAT_PROT_READ ? PROT_READ : 0; }

int ps4_os_reserve(uint64_t a, uint64_t n) {
    ALIGNED(a, n);
    void *p = mmap((void *)(uintptr_t)a, n, PROT_NONE,
                   MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE | MAP_FIXED_NOREPLACE, -1, 0);
    return p == (void *)(uintptr_t)a;
}
int ps4_os_back(uint64_t a, uint64_t n, int64_t *phys) {
    ALIGNED(a, n);
    *phys = next_phys, next_phys += (int64_t)n, live += (int64_t)n;
    return !mprotect((void *)(uintptr_t)a, n, PROT_READ | PROT_WRITE);
}
int ps4_os_unback(uint64_t a, uint64_t n, int64_t phys) {
    ALIGNED(a, n);
    assert(phys > 0);
    live -= (int64_t)n;
    return !madvise((void *)(uintptr_t)a, n, MADV_DONTNEED) && !mprotect((void *)(uintptr_t)a, n, PROT_NONE);
}
int ps4_os_protect(uint64_t a, uint64_t n, int prot) {
    ALIGNED(a, n);
    return !mprotect((void *)(uintptr_t)a, n, host_prot(prot));
}
void *ps4_os_alloc(size_t n, int64_t *phys) {
    *phys = 1;
    void *p = mmap(NULL, n, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    return p == MAP_FAILED ? NULL : p;
}
void ps4_os_free(void *p, size_t n, int64_t phys) { (void)phys; munmap(p, n); }
int ps4_os_readable(uint64_t a, uint64_t *end) { (void)a, (void)end; return 0; }

#define BASE 0x200000000ull

int main(void) {
    volatile uint8_t *m = (void *)(uintptr_t)BASE;
    uint64_t end;
    assert(plat_mem_reserve(BASE, 64ull << 20, 1));       // crosses a leaf
    assert(!plat_mem_reserve(BASE + 0x1000, 0x1000, 0));  // taken
    assert(plat_mem_state(BASE, BASE + (64ull << 20), &end) == PLAT_MEM_RESERVED && end == BASE + (64ull << 20));
    assert(!plat_mem_protect(BASE, 0x1000, PLAT_PROT_READ));   // not committed
    // one 4 KiB page takes one 16 KiB page
    assert(plat_mem_commit(BASE + 0x1000, 0x1000) && live == PS4_PAGE);
    assert(plat_mem_state(BASE + 0x1000, BASE + 0x10000, &end) == PLAT_PROT_RW && end == BASE + 0x2000);
    assert(plat_mem_state(BASE, BASE + 0x10000, &end) == PLAT_MEM_RESERVED && end == BASE + 0x1000);
    m[0x1000] = 7;
    // a neighbour in the same 16 KiB page takes nothing more and leaves the first alone
    assert(plat_mem_commit(BASE + 0x2000, 0x1000) && live == PS4_PAGE && m[0x1000] == 7);
    m[0x2000] = 9;
    // read-only for one page, the neighbour stays writable
    assert(plat_mem_protect(BASE + 0x1000, 0x1000, PLAT_PROT_READ));
    m[0x2000] = 10;
    // giving one up zeroes it and keeps the memory for the other
    assert(plat_mem_decommit(BASE + 0x2000, 0x1000) && live == PS4_PAGE && m[0x1000] == 7);
    assert(plat_mem_commit(BASE + 0x2000, 0x1000) && m[0x2000] == 0 && m[0x1000] == 7);
    assert(plat_mem_decommit(BASE + 0x1000, 0x2000) && live == 0);
    assert(plat_mem_commit(BASE + 0x1000, 0x1000) && m[0x1000] == 0);
    // a run across a leaf boundary (32 MiB), then partly given back
    uint64_t at = (BASE + (32ull << 20)) - 0x6000;
    assert(plat_mem_commit(at, 0xC000));
    ((volatile uint8_t *)(uintptr_t)at)[0xBFFF] = 1;
    assert(plat_mem_readable(at, 0xC000) && !plat_mem_readable(BASE + 0x100000, 1));
    assert(plat_mem_decommit(BASE, 64ull << 20) && live == 0);
    assert(plat_mem_state(at, at + 0x1000, &end) == PLAT_MEM_RESERVED);
    assert(plat_mem_written(BASE, 0x1000, &end, 1, 0) == UINT64_MAX);
    uint8_t *a = plat_mem_alloc(100);
    assert(a && a[99] == 0);
    puts("ps4_vm_test OK");
    return 0;
}
