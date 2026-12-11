# Soal 01 — Intip Memori

## Cerita Singkat
Sebuah terminal akses tidak menyimpan kode yang benar secara utuh di dalam binary. Kode tersebut baru dirakit di memori sesaat sebelum dibandingkan dengan masukan, lalu langsung dihapus kembali. Amati program di `dist/` saat sedang berjalan tanpa membuka `src/` atau `solution/`.

## Konsep Inti
Data yang dibentuk saat runtime tidak terlihat oleh `strings` maupun inspeksi `.rodata`, tetapi tetap harus berada di memori dalam bentuk akhirnya pada saat dipakai. Pada System V AMD64, fungsi pembanding seperti `memcmp(a, b, n)` menerima kedua pointer di `rdi` dan `rsi`, sehingga breakpoint pada titik perbandingan memungkinkan kita membaca nilai pembanding langsung dari memori sebelum program menghapusnya.

## Tujuan
- Memasang breakpoint pada fungsi validasi maupun fungsi library yang dipanggilnya.
- Membaca isi buffer input dan buffer pembanding dari register argumen dengan `x/s`.
- Memahami syarat yang harus dipenuhi input agar eksekusi mencapai titik perbandingan.

## Tool yang Disarankan
- `gdb` / `pwndbg`, `objdump -d -M intel`, `nm`, `ltrace`
