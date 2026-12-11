#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct titik {
    int x;
    int y;
    long bobot;
};

int angka_global = 0x1337;
static const char pesan_global[] = "halo dari .rodata";

int kuadrat(int n) {
    return n * n;
}

long hitung_bobot(struct titik *t) {
    long hasil = (long)kuadrat(t->x) + (long)kuadrat(t->y);
    t->bobot = hasil;
    return hasil;
}

void isi_buffer(char *buf, size_t n) {
    for (size_t i = 0; i < n - 1; i++) {
        buf[i] = (char)('a' + (i % 26));
    }
    buf[n - 1] = '\0';
}

int pilih_mode(int argc, char **argv) {
    if (argc > 1) {
        return atoi(argv[1]);
    }
    return 0;
}

int main(int argc, char **argv) {
    struct titik t = {3, 4, 0};
    char buf[16];
    char *heap = malloc(32);

    if (heap == NULL) {
        return 1;
    }

    isi_buffer(buf, sizeof(buf));
    strcpy(heap, pesan_global);
    long bobot = hitung_bobot(&t);
    int mode = pilih_mode(argc, argv);

    printf("Buffer stack : %s\n", buf);
    printf("Buffer heap  : %s\n", heap);
    printf("Bobot titik  : %ld\n", bobot);
    printf("Angka global : 0x%x\n", angka_global);

    if (mode == 42) {
        printf("Mode rahasia aktif.\n");
    } else {
        printf("Mode normal (%d).\n", mode);
    }

    free(heap);
    return 0;
}
