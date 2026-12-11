# Hints — Gerbang Register

1. Gunakan `nm` atau daftar label pada `objdump -d -M intel` untuk mengidentifikasi fungsi-fungsi pembantu yang dipanggil dari `main`.
2. Perhatikan nilai yang dimuat ke register `edi`, `esi`, dan `edx` tepat sebelum instruksi `call`, serta bagaimana `eax` diuji dengan `test eax, eax` sesudahnya.
3. Ingat bahwa pada kompilasi `-O0`, cabang `if (kondisi)` di C umumnya dikompilasi menjadi lompatan keluar (`jne`, `jle`, `jge`) ketika kondisi tersebut gagal dipenuhi.
