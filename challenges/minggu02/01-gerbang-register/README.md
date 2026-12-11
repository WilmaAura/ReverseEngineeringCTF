# Soal 01 — Gerbang Register

## Cerita Singkat
Sebuah modul pemeriksa akses memvalidasi masukan melalui beberapa fungsi kecil yang memanfaatkan operasi aritmetika register serta percabangan bertingkat. Analisislah alur fungsi pada binary di `dist/` menggunakan disassembler tanpa membuka `src/` atau `solution/`.

## Konsep Inti
Dalam x86-64 System V AMD64, pemanggilan fungsi meneruskan argumen lewat `rdi`, `rsi`, dan `rdx`, lalu mengembalikan hasil evaluasi di `rax`/`eax`. Compiler menerjemahkan ekspresi `if/else` menjadi pasangan instruksi pembanding (`cmp` atau `test`) yang diikuti *conditional jump* (`je`, `jne`, `jg`, `jl`) dengan logika lompatan yang sering kali merupakan komplemen dari kondisi sumber C.

## Tujuan
- Menelusuri argumen masuk dan nilai return antarfungsi pada keluaran `objdump -d -M intel`.
- Membaca ekspresi aritmetika register dan memetakan syarat percabangan `cmp`/`test` untuk memahami kriteria validasi.

## Tool yang Disarankan
- `file`, `nm`, `readelf`, `objdump -d -M intel`
