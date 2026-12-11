# Writeup Konseptual — Intip Memori

Fungsi `verifikasi_kode` menolak input yang panjangnya tidak sama dengan panjang tabel `kode_terkunci`, lalu merakit kode yang diharapkan ke buffer stack melalui XOR antara tabel tersebut dan keystream `xorshift32` berseed konstan. Buffer itu dibandingkan dengan input menggunakan `memcmp` dan segera dinolkan dengan `memset`. Pendekatan dinamisnya adalah menyiapkan input dummy dengan panjang yang tepat, memasang breakpoint di `memcmp`, lalu membaca pointer argumen kedua (`rsi`) dengan `x/s` untuk memperoleh kode dalam bentuk plaintext sebelum dihapus.
