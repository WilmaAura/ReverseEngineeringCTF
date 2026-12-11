#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const uint8_t jalur_terkunci[16] = {
    0x6e, 0x35, 0x2c, 0x31, 0x6e, 0x6f, 0x32, 0x24,
    0x32, 0x28, 0x1e, 0x33, 0x24, 0x1e, 0x2c, 0x72
};

static const uint8_t muatan[29] = {
    0x0f, 0x58, 0xfc, 0x57, 0x8d, 0x47, 0xbb, 0x61,
    0x3e, 0x28, 0x57, 0x0e, 0xb0, 0xce, 0x7e, 0x97,
    0xda, 0x10, 0x65, 0xab, 0xc7, 0xd1, 0x35, 0x8e,
    0xd3, 0xe3, 0x4b, 0xbf, 0xa5
};

static uint32_t lcg_state;

static uint8_t langkah_lcg(void) {
    lcg_state = lcg_state * 1103515245U + 12345U;
    return (uint8_t)(lcg_state >> 16);
}

static uint8_t rol8(uint8_t v, unsigned r) {
    return (uint8_t)((v << r) | (v >> (8U - r)));
}

static int lingkungan_siap(void) {
    char jalur[sizeof(jalur_terkunci) + 1];

    for (size_t i = 0; i < sizeof(jalur_terkunci); i++) {
        jalur[i] = (char)(jalur_terkunci[i] ^ 0x41U);
    }
    jalur[sizeof(jalur_terkunci)] = '\0';

    FILE *f = fopen(jalur, "r");
    explicit_bzero(jalur, sizeof(jalur));
    if (f == NULL) {
        return 0;
    }
    fclose(f);
    return 1;
}

static char *dekripsi_muatan(void) {
    size_t n = sizeof(muatan);
    char *buf = malloc(n + 1);

    if (buf == NULL) {
        return NULL;
    }

    lcg_state = 0x00C0FFEEU;
    for (size_t i = 0; i < n; i++) {
        buf[i] = (char)(rol8(muatan[i], 3) ^ langkah_lcg());
    }
    buf[n] = '\0';
    return buf;
}

static uint64_t hitung_token(const char *s) {
    uint64_t h = 0xcbf29ce484222325ULL;
    while (*s) {
        h ^= (uint8_t)*s++;
        h *= 0x100000001b3ULL;
    }
    return h;
}

int main(void) {
    printf("=== Tangkap Dekripsi ===\n");

    if (!lingkungan_siap()) {
        printf("Lingkungan sesi belum siap.\n");
        return 1;
    }

    char *rahasia = dekripsi_muatan();
    if (rahasia == NULL) {
        return 1;
    }

    uint64_t token = hitung_token(rahasia);
    explicit_bzero(rahasia, sizeof(muatan) + 1);
    free(rahasia);

    printf("Token sesi: %016llx\n", (unsigned long long)token);
    printf("Data sesi telah dihapus dari memori.\n");
    return 0;
}
