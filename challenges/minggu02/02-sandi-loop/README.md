# Soal 02 — Sandi Loop

## Cerita Singkat
Sebuah utilitas pemeriksa sandi memproses setiap karakter masukan secara berurutan di dalam perulangan sebelum mencocokkannya dengan tabel byte konstan di memori. Analisislah binary di `dist/` melalui disassembly tanpa membuka `src/` atau `solution/`.

## Konsep Inti
Perulangan `for` pada x86-64 hasil kompilasi `-O0` memiliki pola khas berupa inisialisasi pencacah di stack, lompatan menuju evaluasi batas (`cmp` + *conditional jump*), eksekusi badan loop, dan penambahan pencacah di akhir blok. Apabila badan loop menggabungkan operasi bitwise (`xor`) berbasis indeks dan pergeseran aritmetika (`add`), pemulihan nilai awal menuntut penerapan operasi kebalikan dalam urutan yang terbalik.

## Tujuan
- Mengenali struktur kontrol perulangan (inisialisasi, kondisi batas, kenaikan indeks, dan *early exit*) pada `objdump -d -M intel`.
- Melacak urutan transformasi karakter di dalam loop dan merumuskan operasi inversnya terhadap data di `.rodata`.

## Tool yang Disarankan
- `file`, `readelf`, `objdump -d -M intel`, `objdump -s -j .rodata`, `python3`
