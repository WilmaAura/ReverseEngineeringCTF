#include <stdio.h>

int hitung_rumus(int a, int b, int c) {
    int jumlah = a + b;
    int hasil = (jumlah * 2) - c;
    return hasil;
}

int klasifikasi_nilai(int nilai, int ambang) {
    if (nilai > ambang) {
        return 1;
    } else if (nilai == ambang) {
        return 0;
    }
    return -1;
}

int jumlah_deret(int batas) {
    int total = 0;
    for (int i = 1; i <= batas; i++) {
        total += i;
    }
    return total;
}

int main(void) {
    int r1 = hitung_rumus(7, 5, 4);
    int r2 = klasifikasi_nilai(r1, 20);
    int r3 = jumlah_deret(5);

    printf("Rumus       : %d\n", r1);
    printf("Klasifikasi : %d\n", r2);
    printf("Deret       : %d\n", r3);
    return 0;
}
