# Soal 02 — Brankas Byte

## Cerita Singkat
Versi baru program verifikasi lokal ini tidak lagi menyimpan teks pembanding dalam bentuk ASCII polos dan telah di-`strip`. Analisislah binary di `dist/` tanpa membuka `src/` atau `solution/`.

## Konsep Inti
Utilitas `strings` hanya mengekstrak rangkaian byte yang berada dalam rentang ASCII printable, sehingga data konstan yang telah ditransformasi ke byte non-printable di `.rodata` tidak akan muncul. Inspeksi section secara langsung (`readelf`, `objdump -s`, atau `xxd`) diperlukan untuk menemukan tabel byte mentah dan memahami pemetaan balik yang diterapkan program.

## Tujuan
- Mengenali perbedaan binary `stripped` pada hasil triage awal.
- Menemukan lokasi data byte non-ASCII di section `.rodata` dan memahami mekanisme transformasi byte statis.

## Tool yang Disarankan
- `file`, `readelf`, `objdump`, `xxd`, `python3`
