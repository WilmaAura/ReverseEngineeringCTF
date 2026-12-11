# Hints — Lompat Cabang

1. Gunakan `nm` untuk menemukan fungsi pemeriksa lisensi, lalu lihat di disassembly `main` bagaimana nilai return-nya diuji (`test eax, eax` diikuti `je`/`jne`). Perhatikan juga syarat panjang minimum input di awal fungsi pemeriksa.
2. Pasang breakpoint pada fungsi pemeriksa, jalankan program dengan input sembarang yang memenuhi panjang minimum, lalu gunakan `finish` untuk berhenti tepat setelah fungsi tersebut kembali ke `main`.
3. Pada titik itu, nilai `rax` menentukan cabang yang diambil. Ubah nilainya dengan `set $rax = ...` lalu `continue`. Sebagai alternatif, ubah `$rip` ke alamat awal blok sukses.
