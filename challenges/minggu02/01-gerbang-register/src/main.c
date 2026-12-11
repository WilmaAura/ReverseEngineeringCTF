#include <stddef.h>
#include <stdio.h>
#include <string.h>

static const char expected_gate[] = "CTF{<conceptual_placeholder>}";

int hitung_gerbang(int a, int b, int c) {
    int ganda = a * 2;
    int selisih = ganda + b - c;
    return selisih;
}

int cek_bingkai(const char *input, int panjang) {
    if (panjang != 29) {
        return 0;
    }
    if (input[0] != 'C' || input[3] != '{' || input[panjang - 1] != '}') {
        return 0;
    }
    if ((int)input[4] <= 0x20 || (int)input[4] >= 0x7f) {
        return 0;
    }
    return 1;
}

int verifikasi_gerbang(const char *input) {
    int panjang = (int)strlen(input);
    if (!cek_bingkai(input, panjang)) {
        return 0;
    }

    int skor_header = hitung_gerbang((unsigned char)input[0],
                                     (unsigned char)input[1],
                                     (unsigned char)input[2]);
    if (skor_header != 148) {
        return 0;
    }

    return strcmp(input, expected_gate) == 0;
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
