# Hints — Sandi Loop

1. Temukan fungsi pemeriksa di `objdump -d -M intel` lalu amati variabel lokal di stack (`[rbp-...]`) yang diinisialisasi ke `0` dan ditambah `1` pada setiap akhir iterasi.
2. Catat urutan persis instruksi yang memodifikasi byte masukan `input[i]` sebelum dibandingkan (`cmp`) dengan elemen tabel di `.rodata`.
3. Untuk membalik komposisi operasi berurutan pada aritmetika byte modulo 256, batalkan operasi terakhir terlebih dahulu sebelum membalik operasi pertamanya.
