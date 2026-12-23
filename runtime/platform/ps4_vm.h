// The memory calls ps4_vm.c makes of the system, apart from it so its bookkeeping can be tested on a PC
// (tests/ps4_vm_test.c). Every address and length is a multiple of PS4_PAGE. prot is a PLAT_PROT_* value.
#pragma once
#include <stddef.h>
#include <stdint.h>

#define PS4_PAGE 0x4000ull

int ps4_os_reserve(uint64_t addr, uint64_t n);       // exactly there, no access; 0 when any of it is taken
// Physical memory for [addr, addr + n) of a reserved range, mapped read-write; *phys names it. 1 on success.
int ps4_os_back(uint64_t addr, uint64_t n, int64_t *phys);
// Gives the physical memory back; the range is reserved again.
int ps4_os_unback(uint64_t addr, uint64_t n, int64_t phys);
int ps4_os_protect(uint64_t addr, uint64_t n, int prot);
// Read-write memory anywhere, physical memory and all; NULL on failure. ps4_os_free takes what it returned.
void *ps4_os_alloc(size_t n, int64_t *phys);
void ps4_os_free(void *p, size_t n, int64_t phys);
// Whether address addr, outside every reservation made here, can be read; *end: how far that answer holds.
int ps4_os_readable(uint64_t addr, uint64_t *end);
