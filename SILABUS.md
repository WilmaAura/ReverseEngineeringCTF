# Silabus Belajar Reverse Engineering CTF (8 Minggu)

## Ringkasan Program
- **Target**: Pemula (memahami dasar pemrograman, belum paham assembly) menuju kemampuan menyelesaikan soal RE CTF tingkat *easy* hingga *medium* di **Linux x86-64**.
- **Durasi**: 8 minggu, ~6 jam/minggu (~2 jam materi, ~3 jam praktik & soal, ~1 jam catatan/review).
- **Struktur Folder**:
  - Soal kurikulum berada di `challenges/mingguXX/<nama-soal>/` dengan format `README.md`, `dist/`, `src/`, `HINTS.md`, dan `solution/`.
  - Folder berawalan `00-lab-*` adalah lab pengantar tanpa flag.
  - Folder `Executables/` berisi binary Windows PE tambahan dan terpisah dari kurikulum ELF ini.

---

## Status Tool di Lingkungan Lokal (CachyOS / Arch Linux)
- **Sudah terpasang**: `gcc`, `g++`, `make`, `file`, `strings`, `objdump`, `readelf`, `nm`, `strip`, `xxd`, `hexdump`, `gdb`, `pwndbg`, `python3`, `pwntools`, `capstone`, `pyelftools`.
- **Perlu dipasang (sesuai minggu terkait)**:
  - Minggu 1 & 3 (`ltrace`, `strace`): `sudo pacman -S strace ltrace`
  - Minggu 4–8 (`Ghidra`): `sudo pacman -S ghidra`
  - Minggu 7 (`UPX`, opsional): `sudo pacman -S upx`
  - Minggu 8 (`Z3` untuk Python): `sudo pacman -S python-z3`

---

## Minggu 1 — Pengenalan ELF, Triage Awal, & Data Statis
- **Tujuan**: Mengidentifikasi karakteristik binary ELF x86-64 dan mengekstrak informasi dasar tanpa harus membaca assembly secara penuh.
- **Konsep**: Compilation pipeline (C → object → ELF), section ELF utama (`.text`, `.rodata`, `.data`), simbol (`stripped` vs `unstripped`), representasi ASCII/hex, little-endian.
- **Tool**: `file`, `strings`, `readelf`, `nm`, `xxd` / `hexdump`.
- **Latihan**:
  1. Inspeksi metadata dan daftar section beberapa binary Linux menggunakan `file`, `readelf -S`, dan `nm`.
  2. Soal 1: Triage binary untuk menemukan informasi statis menggunakan `strings` dan inspeksi section.
  3. Soal 2: Mengekstrak dan mendekode data byte di `.rodata` yang tidak muncul lewat `strings`.
- **Tanda Sudah Paham**: Mampu menentukan arsitektur, tipe linking, status `stripped`, menemukan data di `.rodata`, dan memahami batas kegunaan `strings`.

---

## Minggu 2 — Dari C ke Assembly x86-64 Dasar
- **Tujuan**: Memahami pemetaan konstruksi dasar bahasa C (variabel, aritmetika, `if/else`, loop, fungsi) ke instruksi x86-64.
- **Konsep**: General-purpose registers (`rax`, `rbx`, `rcx`, `rdx`, `rdi`, `rsi`, `rsp`, `rbp`), Intel syntax, System V AMD64 calling convention, stack frame, `cmp`/`test` + conditional jumps (`je`, `jne`, `jg`, `jl`), struktur loop.
- **Tool**: `gcc` (`-S`, `-O0`, `-O2`), `objdump -d -M intel`, `readelf`.
- **Latihan**:
  1. Compile potongan kode C sendiri (`if`, `for`, fungsi berparameter) dan cocokkan dengan output `objdump -d -M intel`.
  2. Soal 1: Membaca validasi aritmetika dan percabangan sederhana langsung dari disassembly.
  3. Soal 2: Melacak loop transformasi karakter sederhana (mis. XOR/offset) dari assembly untuk membalik logika cek.
- **Tanda Sudah Paham**: Bisa membaca fungsi C kecil dalam Intel assembly, mengenali argumen fungsi, nilai return (`rax`), kondisi percabangan, dan logika loop tanpa decompiler.

---

## Minggu 3 — Dynamic Analysis dengan GDB & pwndbg
- **Tujuan**: Menjalankan, menghentikan, menginspeksi memori/register, dan mengamati alur eksekusi binary saat runtime.
- **Konsep**: Breakpoint (simbol & offset PIE), stepping (`ni`, `si`, `finish`), inspeksi register & memori (`x/`, stack/heap), manipulasi nilai register/memori saat runtime, tracing panggilan library & syscall.
- **Tool**: `gdb`, `pwndbg`, `ltrace`, `strace`.
- **Latihan**:
  1. Pasang breakpoint pada fungsi validasi, amati isi buffer input dan nilai pembanding di memori.
  2. Praktik melewati cabang pemeriksaan secara dinamis dengan memodifikasi register/return value di debugger.
  3. Menangkap data hasil dekripsi yang baru dibentuk di memori saat program berjalan.
- **Tanda Sudah Paham**: Nyaman bernavigasi di `gdb`/`pwndbg` (termasuk pada binary PIE/stripped), membaca isi memori/stack, dan mengambil hasil komputasi runtime.

---

## Minggu 4 — Static Analysis & Decompilation dengan Ghidra
- **Tujuan**: Menganalisis binary berukuran menengah dan `stripped` secara terstruktur menggunakan decompiler.
- **Konsep**: Control Flow Graph (CFG), Cross-References (XREFs), menemukan `main` dari `_start`, renaming simbol, retyping variabel/array, membaca pseudocode secara kritis dan memvalidasinya dengan disassembly.
- **Tool**: `Ghidra`, `gdb`/`pwndbg`.
- **Latihan**:
  1. Import binary `stripped` ke Ghidra, temukan `main`, lalu rapikan nama fungsi dan tipe variabel hingga alur program jelas.
  2. Menganalisis program validasi multi-fungsi dengan melacak XREF dari pesan output ke logika pemeriksa.
- **Tanda Sudah Paham**: Mampu memetakan alur program `stripped` di Ghidra dengan cepat, memanfaatkan XREF secara efektif, dan memverifikasi temuan statis secara dinamis.

---

## Minggu 5 — Struktur Data, Pointer, & Algoritma Umum CTF
- **Tujuan**: Mengenali representasi array, struct, pointer, operasi bitwise, serta efek optimasi compiler pada disassembly/decompilation.
- **Konsep**: Pointer arithmetic & indexing (`[base + idx*scale]`), struct layout & alignment, bitwise (`XOR`, `AND`, `OR`, shift/rotate), lookup table sederhana, perbedaan hasil kompilasi `-O0` vs `-O2`.
- **Tool**: `Ghidra`, `objdump`, `gdb`/`pwndbg`, `python3`.
- **Latihan**:
  1. Rekonstruksi struct dan array di Ghidra dari binary yang dicompile dengan optimasi `-O2`.
  2. Menganalisis transformasi custom (kombinasi bitwise, aritmetika modular, dan tabel substitusi) lalu menulis fungsi invers-nya dengan Python.
- **Tanda Sudah Paham**: Mampu membaca akses memori berbasis offset, mengenali pola operasi bitwise/substitusi, dan menuliskan algoritma kebalikannya.

---

## Minggu 6 — Anti-Debugging Sederhana & Binary Patching
- **Tujuan**: Mengenali teknik anti-debugging dasar di Linux dan memahami cara melanjutkan analisis secara dinamis maupun melalui patching.
- **Konsep**: Deteksi debugger sederhana (`ptrace(PTRACE_TRACEME)`, pembacaan `TracerPid` di `/proc/self/status`, timing check dasar), patching instruksi cabang (`jz`/`jnz` atau `NOP`), pengaturan signal handling di GDB.
- **Tool**: `Ghidra`, `gdb`/`pwndbg`, `strace`, `python3` / hex editor.
- **Latihan**:
  1. Mengidentifikasi titik pemeriksaan anti-debug menggunakan `strace` dan analisis XREF di Ghidra.
  2. Melanjutkan analisis binary anti-debug baik lewat manipulasi return value di GDB maupun binary patching statis.
- **Tanda Sudah Paham**: Cepat menyadari indikasi anti-debugging saat program gagal jalan di debugger dan tahu memilih pendekatan bypass dinamis atau patching.

---

## Minggu 7 — Light Obfuscation, Packing, & Custom Control Flow
- **Tujuan**: Menganalisis binary yang di-pack atau memakai obfuscation ringan khas CTF tingkat *easy–medium*.
- **Konsep**: Binary packing & unpacking (karakteristik UPX, section/entropy), runtime string decryption, *opaque predicates*, *dead/junk code*, pengantar *control flow flattening* / state machine sederhana.
- **Tool**: `file`, `readelf`, `upx`, `Ghidra`, `gdb`/`pwndbg`, `python3`.
- **Latihan**:
  1. Mengenali binary yang di-pack dengan UPX, melakukan unpack, lalu menganalisis logika aslinya.
  2. Membedah binary dengan string terenkripsi saat runtime dan percabangan pengecoh untuk mengisolasi fungsi pengecek utama.
- **Tanda Sudah Paham**: Mampu membedakan binary normal vs packed, tidak terkecoh kode pengecoh, dan tahu kapan pendekatan dinamis lebih efisien daripada deobfuscation statis total.

---

## Minggu 8 — Scripting Solver & Otomatisasi Analisis
- **Tujuan**: Mengotomatisasi ekstraksi data dan pemecahan soal RE multi-constraint dengan Python dan SMT solver.
- **Konsep**: Parsing section/byte ELF lewat script (`pyelftools` / `pwntools`), pemodelan constraint aritmetika & bitwise dengan `z3`, automasi inspeksi runtime via GDB Python API, integrasi alur kerja RE (*triage* → statis → dinamis → solver).
- **Tool**: `python3`, `z3`, `pwntools` / `pyelftools`, `gdb`, `Ghidra`.
- **Latihan**:
  1. Membuat script Python yang mengekstrak array target dari binary ELF dan menyelesaikan transformasi secara otomatis.
  2. Memodelkan sistem persamaan/constraint karakter dengan `z3` untuk menemukan input yang memenuhi seluruh syarat.
  3. Mini-capstone: menyelesaikan satu soal gabungan (`stripped` + transformasi berlapis + anti-debug ringan) beserta writeup terstruktur.
- **Tanda Sudah Paham**: Mampu memilih strategi tercepat pada soal CTF baru dan menulis solver script yang bersih serta reproducible.

---

## Status Soal

| Minggu | Folder | Deskripsi | Status |
|--------|--------|-----------|--------|
| 1 | `00-lab-elf-dasar` | Lab inspeksi metadata ELF, section, dan simbol (`stripped` vs `unstripped`). | Tersedia |
| 1 | `01-catatan-rahasia` | Triage ELF dasar (`file`, `strings`, `readelf`); satu-satunya soal dengan flag yang dapat ditemukan lewat `strings`. | Tersedia |
| 1 | `02-brankas-byte` | Ekstraksi dan decoding data statis non-plaintext dari section `.rodata` (tidak terlihat di `strings`). | Tersedia |
| 2 | `00-lab-c-ke-asm` | Lab pemetaan C ke assembly x86-64 (`-O0`, `-O2`, `gcc -S`). | Tersedia |
| 2 | `01-gerbang-register` | Analisis fungsi validasi aritmetika & percabangan sederhana di assembly x86-64 (`objdump -d -M intel`). | Tersedia |
| 2 | `02-sandi-loop` | Analisis loop transformasi karakter sederhana dari assembly untuk membalik logika validasi. | Tersedia |
| 3 | `00-lab-gdb-dasar` | Lab breakpoint (simbol & alamat PIE), stepping, inspeksi register/memori, dan manipulasi nilai runtime. | Tersedia |
| 3 | `01-intip-memori` | Membaca nilai pembanding yang dirakit saat runtime dari argumen `memcmp` sebelum dihapus. | Tersedia |
| 3 | `02-lompat-cabang` | Melewati validasi hash satu arah dengan memodifikasi nilai return di debugger. | Tersedia |
| 3 | `03-tangkap-dekripsi` | Binary PIE `stripped`: menemukan file lingkungan lewat syscall `openat`, lalu menangkap hasil dekripsi di heap. | Tersedia |
| 4–8 | — | Soal sesuai topik masing-masing minggu. | Belum dibuat |
