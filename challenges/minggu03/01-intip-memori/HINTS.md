# Hints — Intip Memori

1. Lihat disassembly `verifikasi_kode` dengan `objdump -d -M intel`. Ada pemeriksaan sebelum perbandingan utama; perhatikan nilai konstanta yang dibandingkan dengan hasil `strlen`, lalu siapkan input dummy dengan panjang tersebut di sebuah file agar bisa dipakai dengan `run < file`.
2. Fungsi `memcmp` dipanggil melalui PLT. Breakpoint `break memcmp` tetap bisa dipasang walaupun program belum berjalan, dan argumennya berada di `rdi` dan `rsi`.
3. Saat breakpoint tercapai, salah satu dari `x/s $rdi` atau `x/s $rsi` berisi input dummy, dan yang lain berisi kode yang diharapkan program.
