#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static const uint8_t vault_bytes[] = {
    0xe9, 0xfe, 0xec, 0xd1, 0x96, 0xc9, 0xc5, 0xc4,
    0xc9, 0xcf, 0xda, 0xde, 0xdf, 0xcb, 0xc6, 0xf5,
    0xda, 0xc6, 0xcb, 0xc9, 0xcf, 0xc2, 0xc5, 0xc6,
    0xce, 0xcf, 0xd8, 0x94, 0xd7
};

static const uint8_t byte_mask = 0xaa;

static int check_vault(const char *input) {
    size_t n = sizeof(vault_bytes);
    if (strlen(input) != n) {
        return 0;
    }
    for (size_t i = 0; i < n; i++) {
        if (((uint8_t)input[i] ^ byte_mask) != vault_bytes[i]) {
            return 0;
        }
    }
    return 1;
}

int main(void) {
    char buf[128];

    printf("=== Brankas Byte ===\n");
    printf("Masukkan kunci: ");
    if (!fgets(buf, sizeof(buf), stdin)) {
        return 1;
    }

    buf[strcspn(buf, "\r\n")] = '\0';

    if (check_vault(buf)) {
        printf("Brankas terbuka.\n");
        return 0;
    }

    printf("Kunci ditolak.\n");
    return 1;
}
