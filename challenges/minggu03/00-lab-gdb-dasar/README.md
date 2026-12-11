# Lab 00 — Dasar GDB dan pwndbg

## Gambaran Konsep
Analisis dinamis mengamati program saat benar-benar berjalan. Debugger seperti `gdb` dapat menghentikan eksekusi di titik tertentu (*breakpoint*), menjalankan instruksi satu per satu (*stepping*), serta membaca dan mengubah isi register maupun memori. Binary di Linux modern dikompilasi sebagai PIE (*Position Independent Executable*), sehingga alamat absolut kode baru diketahui setelah program dimuat; `gdb` menonaktifkan ASLR secara default sehingga basis PIE biasanya berada di `0x555555554000`.

## Tujuan
- Memasang breakpoint pada simbol fungsi dan pada alamat instruksi.
- Menggunakan `ni`, `si`, dan `finish` untuk menavigasi alur eksekusi.
- Membaca register, stack, heap, dan variabel global dengan perintah `x/`.
- Mengubah nilai register saat runtime untuk mengubah alur program.
- Membandingkan pengalaman debugging binary dengan dan tanpa debug info (`-g`).

## Tool yang Disarankan
- `gdb`, `pwndbg`, `objdump -d -M intel`, `nm`

## File Latihan
- `dist/lab_gdb`: binary PIE `unstripped` tanpa debug info.
- `dist/lab_gdb_debug`: binary yang sama dengan debug info (`-g`), sehingga `list`, `info locals`, dan `print <variabel>` dapat digunakan.

## Menyiapkan pwndbg
Paket `pwndbg` di Arch menyediakan perintah `pwndbg` yang langsung memuat plugin:

```bash
pwndbg ./dist/lab_gdb
```

Alternatif lain adalah memuatnya secara manual di dalam `gdb` biasa dengan `source /usr/share/pwndbg/gdbinit.py`.

## Latihan
1. Jalankan `./dist/lab_gdb` dan `./dist/lab_gdb 42` di terminal, lalu catat perbedaan outputnya.
2. Pasang breakpoint di `main`, jalankan program, lalu gunakan `info proc mappings` (atau `vmmap` di pwndbg) untuk menemukan basis PIE.
3. Pasang breakpoint di `hitung_bobot`. Pada saat berhenti, register `rdi` berisi pointer ke `struct titik`. Baca isinya dengan `x/2wx $rdi` dan `x/gx $rdi+8`.
4. Gunakan `finish` untuk keluar dari `hitung_bobot` dan amati nilai return di `rax`.
5. Pasang breakpoint di `isi_buffer`, jalankan `finish`, lalu tampilkan buffer stack dengan `x/s` pada argumen pertama yang dicatat sebelumnya.
6. Temukan alamat buffer heap hasil `malloc` (nilai `rax` setelah `malloc` kembali) dan baca isinya dengan `x/s`.
7. Baca variabel global dengan `x/wx &angka_global`, lalu ubah dengan `set {int}&angka_global = 0xbeef` dan amati output program.
8. Tanpa memberikan argumen, buat program mencetak `Mode rahasia aktif.` dengan mengubah nilai return `pilih_mode` setelah `finish`.
9. Ulangi latihan 3 dan 8 menggunakan breakpoint berbasis alamat (`break *0x...`) yang diperoleh dari `objdump -d -M intel` ditambah basis PIE.
10. Buka `dist/lab_gdb_debug` dan bandingkan hasil `list`, `info locals`, serta `print t` dengan binary tanpa debug info.

## Referensi Perintah GDB

| Perintah | Fungsi |
|----------|--------|
| `break main` / `b *0x555555555189` | Breakpoint pada simbol atau alamat |
| `info breakpoints`, `delete <n>` | Melihat dan menghapus breakpoint |
| `run`, `run < input.txt`, `run arg1` | Menjalankan program dengan stdin atau argumen |
| `starti` | Berhenti di instruksi pertama program |
| `ni` / `si` | Satu instruksi (melewati / masuk ke `call`) |
| `finish` | Lanjut sampai fungsi saat ini kembali |
| `continue` | Lanjut sampai breakpoint berikutnya |
| `info registers`, `p/x $rax` | Membaca register |
| `x/s addr`, `x/16bx addr`, `x/4gx $rsp` | Membaca memori sebagai string, byte, atau qword |
| `set $rax = 1` | Mengubah nilai register |
| `set {int}addr = 5` | Mengubah nilai memori |
| `x/10i $rip` | Disassembly di sekitar instruksi saat ini |
| `info proc mappings` | Peta memori proses, termasuk basis PIE |
| `catch syscall openat` | Berhenti saat syscall tertentu dipanggil |

Perintah tambahan pwndbg yang berguna: `context`, `vmmap`, `piebase`, `telescope`, `nextcall`, `breakrva`.
