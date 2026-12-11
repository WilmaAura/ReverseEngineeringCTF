# Soal 03 — Tangkap Dekripsi

## Cerita Singkat
Sebuah agen sesi membawa muatan terenkripsi. Ketika lingkungan yang tepat tersedia, agen mendekripsi muatan tersebut ke memori, menghitung token dari isinya, lalu menghapus jejaknya sebelum keluar. Binary di `dist/` sudah di-`strip`. Siapkan lingkungannya dan tangkap muatan tersebut selagi masih berada di memori, tanpa membuka `src/` atau `solution/`.

## Konsep Inti
Binary `stripped` kehilangan simbol fungsi internal, tetapi panggilan ke library dinamis tetap terlihat melalui PLT (`fopen@plt`, `malloc@plt`, dan seterusnya) dan breakpoint tetap dapat dipasang pada fungsi library maupun alamat `basis PIE + offset`. Syscall yang dipanggil program, misalnya `openat`, dapat diamati dengan `strace` atau `catch syscall` di `gdb` untuk mengetahui sumber daya apa yang dicari program. Data yang hanya hidup sebentar di heap dapat ditangkap dengan berhenti tepat sebelum program menghapusnya.

## Tujuan
- Mengetahui sumber daya eksternal yang dibutuhkan program melalui pengamatan syscall.
- Memasang breakpoint pada binary PIE `stripped`, baik pada fungsi library maupun offset hasil `objdump`.
- Membaca data hasil dekripsi dari heap sebelum dihapus dari memori.

## Tool yang Disarankan
- `gdb` / `pwndbg`, `strace`, `objdump -d -M intel`, `readelf`
