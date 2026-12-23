// The packaged shader cache reader (runtime/platform/ps4_pack.h) against the folder a pack was made from:
//   cc -std=gnu11 -I runtime/platform tests/ps4_pack_test.c -lzstd -o ps4_pack_test && ./ps4_pack_test shaders.pack shader-cache
#include <dirent.h>
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

#include "ps4_pack.h"

static long rd(int fd, void *buf, unsigned long n, long long off) { return pread(fd, buf, n, off); }

int main(int argc, char **argv) {
    if (argc != 3) return fprintf(stderr, "usage: %s PACK FOLDER\n", argv[0]), 2;
    PackIndex x;
    pack_index(&x, rd, open(argv[1], O_RDONLY));
    DIR *d = opendir(argv[2]);
    if (!x.n || !d) return fprintf(stderr, "cannot read the pack or the folder\n"), 1;
    uint32_t found = 0, wrong = 0;
    for (struct dirent *f; (f = readdir(d));) {
        if (strlen(f->d_name) < 64) continue;
        char p[1024];
        snprintf(p, sizeof p, "%s/%s", argv[2], f->d_name);
        FILE *in = fopen(p, "rb");
        uint64_t n = 0;
        uint8_t *got = pack_file(&x, rd, f->d_name, &n), *want = got ? malloc(n + 1) : NULL;
        if (!got || !in || fread(want, 1, n + 1, in) != n || memcmp(got, want, n)) wrong++;
        else found++;
        if (in) fclose(in);
        free(got), free(want);
    }
    int missing_ok = !pack_file(&x, rd, "0000000000000000000000000000000000000000000000000000000000000000.spv", NULL);
    printf("ps4_pack_test: %u of %u files as in the folder, %u wrong\n", found, x.n, wrong);
    return wrong || found != x.n || !missing_ok;
}
