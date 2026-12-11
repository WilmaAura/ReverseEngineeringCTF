# Writeup Konseptual — Catatan Rahasia

Program menyimpan literal teks pembanding sebagai konstanta statis sehingga compiler menempatkannya langsung pada section `.rodata` dalam bentuk byte ASCII polos. Akibatnya, proses triage statis pada binary tanpa enkripsi data sudah cukup untuk mengidentifikasi teks pembanding serta fungsi validasinya tanpa perlu membongkar instruksi mesin secara detail.
