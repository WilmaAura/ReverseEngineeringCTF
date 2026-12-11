# Lab 00 — Pemetaan C ke Assembly x86-64

## Gambaran Konsep
Pada konvensi pemanggilan System V AMD64 di Linux x86-64, argumen integer/pointer dikirim berurutan melalui register `rdi`, `rsi`, `rdx`, `rcx`, `r8`, dan `r9`, sedangkan nilai kembalian ditempatkan di `rax`. Kompilasi tanpa optimasi (`-O0`) mempertahankan kerangka stack (`rbp`/`rsp`) serta struktur percabangan (`cmp`/`test` + *conditional jump*) dan perulangan secara eksplisit, sementara `-O2` menyederhanakan banyak operasi langsung di register.

## Tujuan
- Membandingkan hasil kompilasi C pada `-O0`, `-O2`, dan keluaran assembly langsung (`gcc -S -masm=intel`).
- Mengenali pengiriman argumen fungsi, nilai return di `eax`/`rax`, dan alokasi variabel lokal di stack melalui `objdump -d -M intel`.
- Mengamati pola instruksi `cmp`/`test`, *conditional jump* (`je`, `jne`, `jg`, `jle`), serta struktur loop `for`.

## Tool yang Disarankan
- `gcc`, `objdump -d -M intel`, `readelf`, `nm`

## File Latihan
- `dist/lab_O0`: binary tanpa optimasi untuk membaca struktur stack frame, cabang, dan loop dasar.
- `dist/lab_O2`: binary dengan optimasi untuk mengamati perbedaan penyederhanaan instruksi oleh compiler.
- `dist/lab_O0.s`: berkas teks assembly Intel hasil `gcc -S` dari kode sumber yang sama.
