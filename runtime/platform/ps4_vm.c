// platform.h's virtual memory on the PS4, whose pages are 16 KiB where the runtime works in 4 KiB pages. Not yet run
// on a console.
//
// The state of every 4 KiB page is kept here. Physical memory is held per 16 KiB page: taken when the first of its four
// pages is committed, given back when the last is decommitted. The hardware protection of a 16 KiB page is the most
// permissive of its committed 4 KiB pages, so a page that asked for less can be read or written anyway: protection is
// weaker here than on a PC, never stronger. Writes are not tracked (plat_mem_written).
//
// Nothing is paged in on demand: a commit takes its physical memory at once.
#include <stdlib.h>
#include <string.h>

#include "platform.h"
#include "ps4_vm.h"

#define PG 4096ull
#define SUB (PS4_PAGE / PG)
#define LIMIT (1ull << 39)
#define LEAF_PAGES 2048ull                 // 16 KiB pages per leaf: 32 MiB of address space
#define LEAF_SPAN (LEAF_PAGES * PS4_PAGE)
enum { ST_FREE, ST_RESERVED, ST_NONE, ST_READ, ST_RW };   // ST_NONE.. are committed: PLAT_PROT_* + ST_NONE

typedef struct {
    uint8_t st[LEAF_PAGES * SUB];
    uint8_t backed[LEAF_PAGES];
    int64_t phys[LEAF_PAGES];              // of each backed 16 KiB page
} Leaf;
static Leaf *leaves[LIMIT / LEAF_SPAN];
static PlatMutex lock = PLAT_MUTEX_INIT;

static Leaf *leaf_of(uint64_t a, int make) {
    Leaf **l = &leaves[a / LEAF_SPAN];
    if (!*l && make) *l = calloc(1, sizeof **l);
    return *l;
}
static uint8_t state_of(uint64_t a) {
    Leaf *l = a < LIMIT ? leaves[a / LEAF_SPAN] : NULL;
    return l ? l->st[a % LEAF_SPAN / PG] : ST_FREE;
}
static void state_set(uint64_t a, uint8_t v) { leaf_of(a, 0)->st[a % LEAF_SPAN / PG] = v; }
#define BACKED(a) (leaf_of(a, 0)->backed[(a) % LEAF_SPAN / PS4_PAGE])
#define PHYS(a) (leaf_of(a, 0)->phys[(a) % LEAF_SPAN / PS4_PAGE])
#define DOWN(a) ((a) & ~(PS4_PAGE - 1))
#define UP(a) DOWN((a) + PS4_PAGE - 1)

// The 4 KiB pages [a, end) of the range, all reserved by us.
static int ours(uint64_t a, uint64_t end) {
    if (end > LIMIT || end < a) return 0;
    for (; a < end; a += PG)
        if (state_of(a) == ST_FREE) return 0;
    return 1;
}

// The protection a 16 KiB page needs for its four pages.
static int prot_of(uint64_t g) {
    int p = PLAT_PROT_NONE;
    for (uint64_t a = g; a < g + PS4_PAGE; a += PG) {
        uint8_t s = state_of(a);
        if (s >= ST_NONE && s - ST_NONE > p) p = s - ST_NONE;
    }
    return p;
}

static int apply_prot(uint64_t a, uint64_t end) {
    for (uint64_t g = DOWN(a); g < end; g += PS4_PAGE)
        if (BACKED(g) && !ps4_os_protect(g, PS4_PAGE, prot_of(g))) return 0;
    return 1;
}

int plat_mem_reserve(uint64_t addr, uint64_t n, int watch) {
    (void)watch;
    uint64_t lo = DOWN(addr), hi = UP(addr + n);
    if (!n || hi > LIMIT || hi < lo) return 0;
    plat_mutex_lock(&lock);
    int ok = 1;
    for (uint64_t a = lo; a < hi && ok; a += PG) ok = state_of(a) == ST_FREE;
    for (uint64_t a = lo; a < hi && ok; a = (a / LEAF_SPAN + 1) * LEAF_SPAN) ok = leaf_of(a, 1) != NULL;
    ok = ok && ps4_os_reserve(lo, hi - lo);
    if (ok)
        for (uint64_t a = lo; a < hi; a += PG) state_set(a, ST_RESERVED);
    plat_mutex_unlock(&lock);
    return ok;
}

// Physical memory for every unbacked 16 KiB page of [a, end), a run at a time, zeroed.
static int back(uint64_t a, uint64_t end) {
    for (uint64_t g = DOWN(a); g < end;) {
        if (BACKED(g)) { g += PS4_PAGE; continue; }
        uint64_t h = g + PS4_PAGE;
        while (h < end && !BACKED(h)) h += PS4_PAGE;
        int64_t phys;
        if (!ps4_os_back(g, h - g, &phys)) return 0;
        memset((void *)(uintptr_t)g, 0, h - g);
        for (uint64_t x = g; x < h; x += PS4_PAGE) BACKED(x) = 1, PHYS(x) = phys + (int64_t)(x - g);
        g = h;
    }
    return 1;
}

int plat_mem_commit(uint64_t addr, size_t n) {
    uint64_t lo = addr & ~(PG - 1), hi = (addr + n + PG - 1) & ~(PG - 1);
    plat_mutex_lock(&lock);
    int ok = ours(lo, hi) && back(lo, hi);
    if (ok) {
        for (uint64_t a = lo; a < hi; a += PG) state_set(a, ST_RW);
        ok = apply_prot(lo, hi);
    }
    plat_mutex_unlock(&lock);
    return ok;
}

int plat_mem_decommit(uint64_t addr, uint64_t n) {
    uint64_t lo = addr & ~(PG - 1), hi = (addr + n + PG - 1) & ~(PG - 1);
    plat_mutex_lock(&lock);
    int ok = ours(lo, hi);
    for (uint64_t g = DOWN(lo); ok && g < hi; g += PS4_PAGE) {
        if (BACKED(g)) {   // the pages given up read zero when committed again
            uint64_t x = g > lo ? g : lo, y = g + PS4_PAGE < hi ? g + PS4_PAGE : hi;
            ok = ps4_os_protect(g, PS4_PAGE, PLAT_PROT_RW);
            if (ok) memset((void *)(uintptr_t)x, 0, y - x);
        }
        for (uint64_t a = g; a < g + PS4_PAGE; a += PG)
            if (a >= lo && a < hi) state_set(a, ST_RESERVED);
        if (!ok || !BACKED(g)) continue;
        int live = 0;
        for (uint64_t a = g; a < g + PS4_PAGE; a += PG) live |= state_of(a) >= ST_NONE;
        if (live) ok = ps4_os_protect(g, PS4_PAGE, prot_of(g));
        else if ((ok = ps4_os_unback(g, PS4_PAGE, PHYS(g)))) BACKED(g) = 0;
    }
    plat_mutex_unlock(&lock);
    return ok;
}

int plat_mem_protect(uint64_t addr, uint64_t n, int prot) {
    uint64_t lo = addr & ~(PG - 1), hi = (addr + n + PG - 1) & ~(PG - 1);
    plat_mutex_lock(&lock);
    int ok = ours(lo, hi);
    for (uint64_t a = lo; ok && a < hi; a += PG) ok = state_of(a) >= ST_NONE;   // committed pages only
    if (ok) {
        for (uint64_t a = lo; a < hi; a += PG) state_set(a, (uint8_t)(ST_NONE + prot));
        ok = apply_prot(lo, hi);
    }
    plat_mutex_unlock(&lock);
    return ok;
}

int plat_mem_state(uint64_t addr, uint64_t limit, uint64_t *end) {
    if (addr >= LIMIT) {
        *end = limit;
        return PLAT_MEM_FREE;
    }
    uint64_t lim = limit < LIMIT ? limit : LIMIT, a = addr & ~(PG - 1);
    plat_mutex_lock(&lock);
    uint8_t v = state_of(a);
    for (a += PG; a < lim;) {
        if (v == ST_FREE && !leaves[a / LEAF_SPAN]) a = (a / LEAF_SPAN + 1) * LEAF_SPAN;
        else if (state_of(a) == v) a += PG;
        else break;
    }
    plat_mutex_unlock(&lock);
    *end = a < lim ? a : lim;
    return v == ST_FREE ? PLAT_MEM_FREE : v == ST_RESERVED ? PLAT_MEM_RESERVED : v - ST_NONE;
}

uint64_t plat_mem_written(uint64_t addr, uint64_t n, uint64_t *pages, uint64_t max, int reset) {
    (void)addr, (void)pages, (void)reset;
    return max && n ? UINT64_MAX : 0;   // not tracked: the back end uploads ranges in full
}

// No write faults are caught, so nothing may rely on one: the ps4 profile (cfg.c) turns the freeze and copy-on-write
// features off.
void plat_mem_fault_hook(int (*fn)(uint64_t addr)) { (void)fn; }

// plat_mem_alloc'd blocks, for ps4_mem_free.
typedef struct Block { void *p; int64_t phys; struct Block *next; } Block;
static Block *blocks;

void *plat_mem_alloc(size_t n) {
    Block *b = malloc(sizeof *b);
    size_t size = (size_t)UP(n);
    if (!b || !n || !(b->p = ps4_os_alloc(size, &b->phys))) {
        free(b);
        return NULL;
    }
    memset(b->p, 0, size);
    plat_mutex_lock(&lock);
    b->next = blocks, blocks = b;
    plat_mutex_unlock(&lock);
    return b->p;
}

void ps4_mem_free(void *p, size_t n) {
    plat_mutex_lock(&lock);
    Block **at = &blocks;
    while (*at && (*at)->p != p) at = &(*at)->next;
    Block *b = *at;
    if (b) *at = b->next;
    plat_mutex_unlock(&lock);
    if (b) ps4_os_free(p, (size_t)UP(n), b->phys), free(b);
}

int plat_mem_readable(uint64_t addr, uint64_t n) {
    uint64_t end = addr + (n ? n : 1);
    if (end < addr) return 0;
    for (uint64_t a = addr, next; a < end; a = next) {
        uint8_t s = state_of(a);
        if (s != ST_FREE) {
            // the hardware allows what any page of the 16 KiB page asked for
            if (s < ST_NONE || prot_of(DOWN(a)) == PLAT_PROT_NONE) return 0;
            next = (a | (PG - 1)) + 1;
        } else if (!ps4_os_readable(a, &next) || next <= a) {
            return 0;
        }
    }
    return 1;
}

int plat_mem_read(uint64_t addr, void *out, size_t n) {
    if (!plat_mem_readable(addr, n)) return 0;
    memcpy(out, (const void *)(uintptr_t)addr, n);
    return 1;
}
