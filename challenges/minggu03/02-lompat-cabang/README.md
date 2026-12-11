# Soal 02 — Lompat Cabang

## Cerita Singkat
Sebuah arsip digital hanya terbuka bagi pemilik kunci lisensi yang sah. Kunci tersebut diperiksa melalui sidik (*hash*) satu arah, sehingga menebaknya secara langsung tidak praktis. Temukan cara agar program di `dist/` tetap membuka arsip tanpa mengetahui kunci yang benar, tanpa membuka `src/` atau `solution/`.

## Konsep Inti
Keputusan "valid" atau "tidak valid" pada program C umumnya bermuara pada satu nilai return di `eax` yang kemudian diuji dengan `test eax, eax` dan diikuti *conditional jump*. Debugger dapat mengubah nilai register tersebut setelah fungsi pemeriksa kembali, atau mengubah flag/`rip` tepat sebelum lompatan, sehingga alur program dibelokkan ke cabang sukses tanpa memenuhi syarat aslinya.

## Tujuan
- Mengidentifikasi fungsi pemeriksa dan titik keputusan percabangannya di `main`.
- Menghentikan program setelah fungsi pemeriksa kembali menggunakan `finish`.
- Memanipulasi nilai return (`rax`) atau alur lompatan agar program menjalankan cabang sukses.

## Tool yang Disarankan
- `gdb` / `pwndbg`, `objdump -d -M intel`, `nm`
