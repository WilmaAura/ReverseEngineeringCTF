#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static const uint8_t gate_shifted[29] = {
    0x98, 0xa9, 0x9b, 0xd0, 0x91, 0xb8, 0xc4, 0xc3,
    0xb8, 0xba, 0xc5, 0xc9, 0xca, 0xb6, 0xc1, 0xb4,
    0xc5, 0xc1, 0xb6, 0xb8, 0xba, 0xbd, 0xc4, 0xc1,
    0xb9, 0xba, 0xc7, 0x93, 0xd2
};

int hitung_linear(int a, int b, int c) {
    int ganda = a * 2;
    int hasil = ganda + b - c;
    return hasil;
}

int cek_rentang_ascii(int ch) {
    if (ch <= 0x20) {
        return 0;
    } else if (ch >= 0x7f) {
        return 0;
    }
    return 1;
}

int cek_pasangan(int kiri, int kanan, int target_jumlah, int target_selisih) {
    if ((kiri + kanan) != target_jumlah) {
        return 0;
    }
    if ((kanan - kiri) != target_selisih) {
        return 0;
    }
    return 1;
}

static int cocokkan_gerbang(const char *input, int panjang) {
    for (int i = 0; i < panjang; i++) {
        uint8_t geser = (uint8_t)((uint8_t)input[i] + 0x55U);
        if (geser != gate_shifted[i]) {
            return 0;
        }
    }
    return 1;
}

int verifikasi_gerbang(const char *input) {
    int panjang = (int)strlen(input);
    if (panjang != 29) {
        return 0;
    }

    if (!cek_rentang_ascii((unsigned char)input[4])) {
        return 0;
    }

    int skor_header = hitung_linear((unsigned char)input[0],
                                    (unsigned char)input[1],
                                    (unsigned char)input[2]);
    if (skor_header != 148) {
        return 0;
    }

    if (!cek_pasangan((unsigned char)input[3], (unsigned char)input[28], 248, 2)) {
        return 0;
    }

    if (!cek_pasangan((unsigned char)input[4], (unsigned char)input[27], 122, 2)) {
        return 0;
    }

    return cocokkan_gerbang(input, panjang);
}

int main(void) {
    char buf[128];

    printf("=== Gerbang Register ===\n");
    printf("Masukkan kode gerbang: ");
    if (!fgets(buf, sizeof(buf), stdin)) {
        return 1;
    }

    buf[strcspn(buf, "\r\n")] = '\0';

    if (verifikasi_gerbang(buf)) {
        printf("Gerbang terbuka.\n");
        return 0;
    }

    printf("Validasi gerbang gagal.\n");
    return 1;
}
