#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static const uint8_t kode_terkunci[29] = {
    0xf5, 0x20, 0xf5, 0x3d, 0x87, 0x32, 0x3f, 0x74,
    0x5c, 0x14, 0x9a, 0xbb, 0x3b, 0xa3, 0x3a, 0xad,
    0x6f, 0xcb, 0x85, 0x97, 0xdc, 0x21, 0xab, 0x6f,
    0xfa, 0x67, 0x14, 0xa0, 0x76
};

static uint32_t acak_state;

static uint32_t xorshift32(void) {
    uint32_t x = acak_state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    acak_state = x;
    return x;
}

static void bentuk_kode(char *out, size_t n) {
    acak_state = 0x2545F491U;
    for (size_t i = 0; i < n; i++) {
        out[i] = (char)(kode_terkunci[i] ^ (uint8_t)(xorshift32() >> 8));
    }
    out[n] = '\0';
}

int verifikasi_kode(const char *input) {
    char harapan[32];
    size_t n = sizeof(kode_terkunci);
    int hasil = 0;

    if (strlen(input) != n) {
        return 0;
    }

    bentuk_kode(harapan, n);
    if (memcmp(input, harapan, n) == 0) {
        hasil = 1;
    }

    memset(harapan, 0, sizeof(harapan));
    return hasil;
}

int main(void) {
    char buf[128];

    printf("=== Intip Memori ===\n");
    printf("Masukkan kode akses: ");
    if (!fgets(buf, sizeof(buf), stdin)) {
        return 1;
    }

    buf[strcspn(buf, "\r\n")] = '\0';

    if (verifikasi_kode(buf)) {
        printf("Kode akses diterima.\n");
        return 0;
    }

    printf("Kode akses ditolak.\n");
    return 1;
}
