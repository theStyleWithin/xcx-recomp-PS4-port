// The packaged shader cache as one file (tools/build_ps4.py writes it). A package with many thousands of files has a
// file table the package tool writes in a form its own reader refuses, so the cache files travel inside one.
// Little-endian: "XCXPACK2", u32 count, u32 0, then count entries sorted by name, then each file as a zstd frame.
#pragma once
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <zstd.h>

typedef struct {
    char name[80];         // the file's name, NUL-padded
    uint64_t off, size;    // its zstd frame, off from the start of the pack
} PackEntry;

typedef struct {
    int fd;
    uint32_t n;
    PackEntry *e;
} PackIndex;

// Reads at most n bytes at off; the platform's pread.
typedef long (*PackRead)(int fd, void *buf, unsigned long n, long long off);

static int pack_read_all(PackRead rd, int fd, void *buf, uint64_t n, uint64_t off) {
    for (uint64_t got = 0; got < n;) {
        long k = rd(fd, (uint8_t *)buf + got, (unsigned long)(n - got), (long long)(off + got));
        if (k <= 0) return 0;
        got += (uint64_t)k;
    }
    return 1;
}

// The pack's index into x; n stays 0 when fd is not a whole pack.
static void pack_index(PackIndex *x, PackRead rd, int fd) {
    uint8_t head[16];
    uint32_t n;
    x->fd = fd, x->n = 0, x->e = NULL;
    if (fd < 0 || !pack_read_all(rd, fd, head, 16, 0) || memcmp(head, "XCXPACK2", 8)) return;
    memcpy(&n, head + 8, 4);
    if (!n || n > 1u << 20 || !(x->e = malloc(n * sizeof *x->e))) return;
    if (pack_read_all(rd, fd, x->e, n * sizeof *x->e, 16)) x->n = n;
}

// The named file as plat_file_read returns one (a NUL after its bytes, free it); NULL when the pack does not hold it.
static uint8_t *pack_file(const PackIndex *x, PackRead rd, const char *name, uint64_t *size) {
    uint32_t lo = 0, hi = x->n;
    while (lo < hi) {
        uint32_t mid = lo + (hi - lo) / 2;
        int c = strncmp(name, x->e[mid].name, sizeof x->e[mid].name);
        if (c < 0) hi = mid;
        else if (c > 0) lo = mid + 1;
        else {
            uint64_t stored = x->e[mid].size;
            uint8_t *frame = stored && stored < 1u << 30 ? malloc((size_t)stored) : NULL, *buf = NULL;
            unsigned long long n = 0;
            if (frame && pack_read_all(rd, x->fd, frame, stored, x->e[mid].off)) n = ZSTD_getFrameContentSize(frame, stored);
            if (n && n < 1u << 30) buf = malloc((size_t)n + 1);   // the two error values are far above the limit
            if (buf && ZSTD_decompress(buf, n, frame, stored) != n) free(buf), buf = NULL;
            free(frame);
            if (!buf) return NULL;
            buf[n] = 0;
            if (size) *size = n;
            return buf;
        }
    }
    return NULL;
}
