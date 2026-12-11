# Lab 00 — Inspeksi Dasar ELF

## Gambaran Konsep
Saat kode C dikompilasi di Linux x86-64, instruksi program ditempatkan di section `.text`, konstanta di `.rodata`, dan variabel global terinisialisasi di `.data`. Pada arsitektur x86-64, angka multi-byte disimpan dalam urutan *little-endian* (byte paling rendah di alamat terendah), sedangkan proses `strip` menghapus tabel simbol tanpa mengubah perilaku eksekusi binary.

## Tujuan
- Mengenali metadata ELF (`file`), daftar section (`readelf -S`), dan simbol (`nm`).
- Membandingkan binary `unstripped` dan `stripped` di folder `dist/`.
- Mengamati representasi ASCII dan *little-endian* secara langsung dengan `strings` dan `xxd`.

## Tool yang Disarankan
- `file`, `readelf`, `nm`, `strings`, `xxd` / `hexdump`

## File Latihan
- `dist/lab_unstripped`: binary dengan tabel simbol utuh.
- `dist/lab_stripped`: binary yang sama setelah `strip`.
