// ps4_vm.h on libkernel: direct memory, mapped where the runtime wants it.
#include <orbis/libkernel.h>

#include "platform.h"
#include "ps4_vm.h"

enum { MAP_AT = 0x10, MAP_NO_OVERWRITE = 0x80, CPU_RW = 0x02, CPU_READ = 0x01, GPU_RW = 0x30, WB_ONION = 0 };

static int hw(int prot) {
    return prot == PLAT_PROT_RW ? CPU_RW | CPU_READ | GPU_RW : prot == PLAT_PROT_READ ? CPU_READ | GPU_RW : 0;
}

static int take(size_t n, int64_t *phys) {
    off_t at = 0;
    if (sceKernelAllocateDirectMemory(0, (off_t)sceKernelGetDirectMemorySize(), n, PS4_PAGE, WB_ONION, &at)) return 0;
    *phys = at;
    return 1;
}

int ps4_os_reserve(uint64_t addr, uint64_t n) {
    void *p = (void *)(uintptr_t)addr;
    return !sceKernelReserveVirtualRange(&p, n, MAP_AT | MAP_NO_OVERWRITE, PS4_PAGE) && p == (void *)(uintptr_t)addr;
}

int ps4_os_back(uint64_t addr, uint64_t n, int64_t *phys) {
    if (!take(n, phys)) return 0;
    void *p = (void *)(uintptr_t)addr;
    if (!sceKernelMapDirectMemory(&p, n, hw(PLAT_PROT_RW), MAP_AT, (off_t)*phys, PS4_PAGE) &&
        p == (void *)(uintptr_t)addr)
        return 1;
    sceKernelReleaseDirectMemory((off_t)*phys, n);
    return 0;
}

int ps4_os_unback(uint64_t addr, uint64_t n, int64_t phys) {
    void *p = (void *)(uintptr_t)addr;
    if (sceKernelMunmap(p, n) || sceKernelReleaseDirectMemory((off_t)phys, n)) return 0;
    return !sceKernelReserveVirtualRange(&p, n, MAP_AT, PS4_PAGE);
}

int ps4_os_protect(uint64_t addr, uint64_t n, int prot) {
    return !sceKernelMprotect((const void *)(uintptr_t)addr, n, hw(prot));
}

void *ps4_os_alloc(size_t n, int64_t *phys) {
    if (!take(n, phys)) return NULL;
    void *p = NULL;
    if (!sceKernelMapDirectMemory(&p, n, hw(PLAT_PROT_RW), 0, (off_t)*phys, PS4_PAGE)) return p;
    sceKernelReleaseDirectMemory((off_t)*phys, n);
    return NULL;
}

void ps4_os_free(void *p, size_t n, int64_t phys) {
    sceKernelMunmap(p, n);
    sceKernelReleaseDirectMemory((off_t)phys, n);
}

int ps4_os_readable(uint64_t addr, uint64_t *end) {
    OrbisKernelVirtualQueryInfo i;
    if (sceKernelVirtualQuery((const void *)(uintptr_t)addr, 0, &i, sizeof i)) return 0;
    *end = (uint64_t)(uintptr_t)i.unk02;
    return (uint64_t)(uintptr_t)i.unk01 <= addr && (i.unk04 & CPU_READ);
}
