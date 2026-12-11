#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define LISENSI_TARGET 0x2d7fc67bb8afc6e3ULL

static const uint8_t arsip_terkunci[29] = {
    0x1f, 0x53, 0x18, 0x6a, 0xac, 0x68, 0x1d, 0x1b,
    0xe7, 0xaa, 0x36, 0xed, 0x4d, 0x32, 0xb6, 0x22,
    0xdc, 0xfb, 0x4f, 0x42, 0x85, 0xf3, 0x2d, 0xe9,
    0xb0, 0x3a, 0x64, 0x97, 0xf5
};

static uint64_t sidik_lisensi(const char *s) {
    uint64_t h = 0xcbf29ce484222325ULL;
    while (*s) {
        h ^= (uint8_t)*s++;
        h *= 0x100000001b3ULL;
    }
    return h;
}

int cek_lisensi(const char *input) {
    if (strlen(input) < 8) {
        return 0;
    }
    if (sidik_lisensi(input) != LISENSI_TARGET) {
        return 0;
    }
    return 1;
}

static void buka_arsip(void) {
    char isi[32];
    size_t n = sizeof(arsip_terkunci);
    uint8_t kunci = 0x5c;

    for (size_t i = 0; i < n; i++) {
        isi[i] = (char)(arsip_terkunci[i] ^ kunci);
        kunci = (uint8_t)(kunci * 5U + 0x3bU);
    }
    isi[n] = '\0';

    printf("Isi arsip: %s\n", isi);
}

int main(void) {
    char buf[128];

    printf("=== Lompat Cabang ===\n");
    printf("Masukkan kunci lisensi: ");
    if (!fgets(buf, sizeof(buf), stdin)) {
        return 1;
    }

    buf[strcspn(buf, "\r\n")] = '\0';

    if (cek_lisensi(buf)) {
        printf("Lisensi valid. Membuka arsip...\n");
        buka_arsip();
        return 0;
    }

    printf("Lisensi ditolak.\n");
    return 1;
}
