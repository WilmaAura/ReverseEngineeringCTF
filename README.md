# Reverse Engineering CTF

Repositori latihan Reverse Engineering (RE) bergaya CTF untuk binary **ELF Linux x86-64**. Materinya disusun bertahap dalam kurikulum 8 minggu, mulai dari triage ELF dasar sampai scripting solver dengan SMT solver.

Rincian kurikulum lengkap ada di [SILABUS.md](SILABUS.md).

## Target

- **Peserta**: pemula yang sudah memahami dasar pemrograman (terutama C), tetapi belum paham assembly.
- **Hasil akhir**: mampu menyelesaikan soal RE CTF tingkat *easy* hingga *medium* di Linux x86-64.
- **Beban belajar**: sekitar 6 jam per minggu (2 jam materi, 3 jam praktik dan soal, 1 jam catatan/review).

## Struktur Repositori

```
.
├── README.md
├── SILABUS.md                 # Kurikulum 8 minggu
├── challenges/
│   ├── minggu01/
│   │   ├── 00-lab-elf-dasar/
│   │   ├── 01-catatan-rahasia/
│   │   └── 02-brankas-byte/
│   ├── minggu02/
│   │   ├── 00-lab-c-ke-asm/
│   │   ├── 01-gerbang-register/
│   │   └── 02-sandi-loop/
│   └── minggu03/
│       ├── 00-lab-gdb-dasar/
│       ├── 01-intip-memori/
│       ├── 02-lompat-cabang/
│       └── 03-tangkap-dekripsi/
└── Executables/               # Kumpulan binary Windows PE (CTF_Level1-13, RunMe_CTF)
```

### Format Folder Soal

Setiap soal di `challenges/mingguXX/<nama-soal>/` mengikuti format berikut:

| Path        | Isi                                                                 |
|-------------|---------------------------------------------------------------------|
| `README.md` | Cerita singkat, konsep inti, tujuan, dan tool yang disarankan.      |
| `dist/`     | Binary yang dianalisis. Ini satu-satunya bagian yang perlu dibuka saat mengerjakan. |
| `HINTS.md`  | Petunjuk bertahap. Buka satu per satu hanya jika buntu.             |
| `src/`      | Source code C dan `Makefile` untuk membangun ulang binary.          |
| `solution/` | `writeup.md` (penjelasan konseptual) dan `solve.py` (template solver). |

Folder berawalan `00-lab-*` adalah lab pengantar tanpa flag. Isinya binary untuk eksplorasi bebas sebelum masuk ke soal.

> **Aturan main**: kerjakan soal hanya dari `dist/`. Hindari membuka `src/` dan `solution/` sebelum soal selesai, karena keduanya berisi jawaban.

## Daftar Soal

### Minggu 1: Pengenalan ELF, Triage Awal, dan Data Statis

| Soal | Topik | Tool Utama |
|------|-------|------------|
| [00-lab-elf-dasar](challenges/minggu01/00-lab-elf-dasar) | Metadata ELF, section, perbandingan binary `stripped` dan `unstripped`, little-endian | `file`, `readelf`, `nm`, `strings`, `xxd` |
| [01-catatan-rahasia](challenges/minggu01/01-catatan-rahasia) | Triage ELF dan pencarian string literal di `.rodata` | `file`, `strings`, `readelf`, `nm` |
| [02-brankas-byte](challenges/minggu01/02-brankas-byte) | Ekstraksi dan decoding byte non-ASCII di `.rodata` pada binary `stripped` | `readelf`, `objdump`, `xxd`, `python3` |

### Minggu 2: Dari C ke Assembly x86-64 Dasar

| Soal | Topik | Tool Utama |
|------|-------|------------|
| [00-lab-c-ke-asm](challenges/minggu02/00-lab-c-ke-asm) | Pemetaan C ke assembly, calling convention System V AMD64, perbandingan `-O0` dan `-O2` | `gcc`, `objdump -d -M intel` |
| [01-gerbang-register](challenges/minggu02/01-gerbang-register) | Validasi aritmetika register dan percabangan bertingkat | `objdump -d -M intel`, `nm` |
| [02-sandi-loop](challenges/minggu02/02-sandi-loop) | Loop transformasi karakter (XOR berbasis indeks dan offset) beserta inversnya | `objdump -d -M intel`, `objdump -s`, `python3` |

### Minggu 3: Dynamic Analysis dengan GDB dan pwndbg

| Soal | Topik | Tool Utama |
|------|-------|------------|
| [00-lab-gdb-dasar](challenges/minggu03/00-lab-gdb-dasar) | Breakpoint simbol dan alamat PIE, stepping, inspeksi register/stack/heap, manipulasi nilai runtime | `gdb`, `pwndbg` |
| [01-intip-memori](challenges/minggu03/01-intip-memori) | Membaca nilai pembanding yang dirakit saat runtime dari argumen `memcmp` | `gdb`, `objdump`, `ltrace` |
| [02-lompat-cabang](challenges/minggu03/02-lompat-cabang) | Membelokkan cabang validasi hash dengan mengubah nilai return di `rax` | `gdb`, `objdump`, `nm` |
| [03-tangkap-dekripsi](challenges/minggu03/03-tangkap-dekripsi) | Binary PIE `stripped`: mengamati syscall, lalu menangkap hasil dekripsi di heap sebelum dihapus | `gdb`, `strace`, `objdump` |

### Rencana Minggu Berikutnya

| Minggu | Topik |
|--------|-------|
| 4 | Static analysis dan decompilation dengan Ghidra |
| 5 | Struktur data, pointer, dan algoritma umum CTF |
| 6 | Anti-debugging sederhana dan binary patching |
| 7 | Light obfuscation, packing, dan custom control flow |
| 8 | Scripting solver dan otomatisasi analisis (`z3`, `pyelftools`, GDB Python API) |

## Prasyarat

Repositori ini dikembangkan di CachyOS (Arch Linux). Distribusi Linux x86-64 lain juga bisa dipakai dengan menyesuaikan perintah instalasi paketnya.

**Tool inti (Minggu 1 dan 2):**

```bash
sudo pacman -S gcc make binutils gdb python
```

`binutils` sudah mencakup `strings`, `objdump`, `readelf`, `nm`, dan `strip`. Untuk `xxd` dan `hexdump`, pasang `vim` (atau `xxd`) dan `util-linux` jika belum ada.

**Tool tambahan sesuai minggu:**

| Minggu | Tool | Perintah |
|--------|------|----------|
| 1, 3 | `strace`, `ltrace` | `sudo pacman -S strace ltrace` |
| 3 | `pwndbg` | `sudo pacman -S pwndbg` (jalankan dengan perintah `pwndbg ./binary`) |
| 4-8 | Ghidra | `sudo pacman -S ghidra` |
| 7 | UPX (opsional) | `sudo pacman -S upx` |
| 8 | Z3 untuk Python | `sudo pacman -S python-z3` |

**Library Python:**

```bash
pip install pwntools capstone pyelftools
```

## Cara Menggunakan

1. Clone repositori:

   ```bash
   git clone git@github.com:WilmaAura/ReverseEngineeringCTF.git
   cd ReverseEngineeringCTF
   ```

2. Masuk ke folder soal dan baca `README.md`-nya:

   ```bash
   cd challenges/minggu01/01-catatan-rahasia
   cat README.md
   ```

3. Analisis binary di `dist/` dengan tool yang disarankan. Contoh triage awal:

   ```bash
   file dist/catatan-rahasia
   readelf -S dist/catatan-rahasia
   strings dist/catatan-rahasia | less
   ```

4. Jika buntu, buka `HINTS.md` secara bertahap.

5. Setelah selesai, bandingkan pendekatanmu dengan `solution/writeup.md`.

Semua flag menggunakan format `CTF{...}`.

### Membangun Ulang Binary

Binary di `dist/` sudah tersedia di repositori. Untuk membangunnya ulang dari source:

```bash
cd challenges/minggu01/01-catatan-rahasia/src
make          # hasil kompilasi ditulis ke ../dist/
make clean    # menghapus hasil kompilasi
```

Binary hasil build lokal bisa sedikit berbeda dari versi di repositori, bergantung pada versi `gcc` yang dipakai. Logika programnya tetap sama.

## Folder Executables

`Executables/` berisi 14 binary **Windows PE32+ x86-64** (`CTF_Level1.exe` sampai `CTF_Level13.exe`, serta `RunMe_CTF.exe`). Folder ini terpisah dari kurikulum ELF di `challenges/` dan bisa dipakai sebagai latihan tambahan analisis statis PE, misalnya dengan Ghidra.

> **Peringatan**: jangan menjalankan binary dari sumber yang tidak dikenal langsung di sistem utama. Gunakan VM atau sandbox untuk analisis dinamis.

## Konvensi Commit

Riwayat commit mengikuti format [Conventional Commits](https://www.conventionalcommits.org/) dengan scope berupa path soal:

```
<type>(mingguXX/<nama-soal>): <deskripsi>
```

| Type | Penggunaan |
|------|------------|
| `feat` | Source code soal baru |
| `build` | Binary hasil kompilasi di `dist/` |
| `docs` | README, HINTS, dan writeup |
| `refactor` | Perubahan logika soal tanpa mengubah konsep |
