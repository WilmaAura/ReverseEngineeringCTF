# Writeup Konseptual — Sandi Loop

Fungsi pemeriksa mengiterasi setiap indeks karakter menggunakan pencacah di stack dan menerapkan komposisi `xor` yang bergantung pada indeks diikuti penambahan offset konstan modulo 256 sebelum membandingkannya dengan array di `.rodata`. Pemulihan dilakukan secara konseptual dengan mengekstrak byte target dari `.rodata` lalu membalik urutan transformasi per indeks (mengurangi offset terlebih dahulu, kemudian menerapkan kembali `xor` dengan kunci indeks yang sama).
