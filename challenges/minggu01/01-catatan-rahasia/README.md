# Soal 01 — Catatan Rahasia

## Cerita Singkat
Sebuah utilitas verifikasi lokal menyimpan catatan akses statis di dalam binary-nya. Tugasmu adalah melakukan triage awal terhadap binary di `dist/` tanpa melihat folder `src/` maupun `solution/`.

## Konsep Inti
String literal dalam program C secara default dikompilasi ke section `.rodata` sebagai rangkaian byte ASCII yang dapat dibaca langsung. Proses triage awal memanfaatkan pemeriksaan format file, daftar section, dan ekstraksi string untuk memetakan data statis sebelum beralih ke analisis assembly.

## Tujuan
- Memverifikasi tipe binary ELF x86-64 dan status simbolnya.
- Menemukan pola format `CTF{...}` yang tersimpan secara statis di binary.

## Tool yang Disarankan
- `file`, `strings`, `readelf`, `nm`
