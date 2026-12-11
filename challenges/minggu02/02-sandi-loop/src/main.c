#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static const uint8_t target_sandi[29] = {
    0xe7, 0xd7, 0xea, 0x04, 0xc2, 0x12, 0x0d, 0x0b,
    0x0f, 0x10, 0x04, 0x01, 0x01, 0xd8, 0xe4, 0x14,
    0xea, 0xdf, 0xdb, 0xdc, 0xd9, 0xd7, 0xdd, 0xdd,
    0xe6, 0xe0, 0xf6, 0xa7, 0xe9
};

int verifikasi_sandi(const char *input) {
    size_t n = sizeof(target_sandi);
    if (strlen(input) != n) {
        return 0;
    }

    for (size_t i = 0; i < n; i++) {
        uint8_t kunci = (uint8_t)(0x93U + (uint8_t)i);
        uint8_t hasil = (uint8_t)(((uint8_t)input[i] ^ kunci) + 0x17U);
        if (hasil != target_sandi[i]) {
            return 0;
        }
    }
    return 1;
}

int main(void) {
    char buf[128];

    printf("=== Sandi Loop ===\n");
    printf("Masukkan sandi: ");
    if (!fgets(buf, sizeof(buf), stdin)) {
        return 1;
    }

    buf[strcspn(buf, "\r\n")] = '\0';

    if (verifikasi_sandi(buf)) {
        printf("Sandi valid.\n");
        return 0;
    }

    printf("Sandi salah.\n");
    return 1;
}
