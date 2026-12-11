# Hints — Tangkap Dekripsi

1. Jalankan program dengan `strace -e trace=openat` atau gunakan `catch syscall openat` di `gdb` (lewati panggilan `openat` milik loader dan library). Path yang gagal dibuka (`ENOENT`) adalah lingkungan yang dicari program; membuat file kosong di path tersebut sudah cukup.
2. Daftar panggilan PLT di `objdump -d -M intel` menunjukkan fungsi library yang dipakai. Perhatikan fungsi yang mengalokasikan memori, fungsi yang menghapus memori, dan urutan pemanggilannya di dalam fungsi utama.
3. Pasang breakpoint pada fungsi penghapus memori dan periksa argumen pertamanya (`rdi`) dengan `x/s` setiap kali breakpoint tercapai. Breakpoint pada `free` juga dapat dipakai, asalkan berhenti sebelum isi buffer dihapus.
