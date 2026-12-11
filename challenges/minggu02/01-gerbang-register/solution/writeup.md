# Writeup Konseptual — Gerbang Register

Validasi dipecah ke beberapa fungsi kecil yang menerima parameter melalui register konvensi System V AMD64 (`rdi`/`edi`, `rsi`/`esi`, `rdx`/`edx`) dan mengembalikan status boolean atau hasil hitung melalui `eax`. Dalam disassembly Intel, syarat panjang, batas karakter (`cmp` + `jle`/`jge`), serta persamaan aritmetika header dapat direkonstruksi dengan menelusuri jalur yang tidak melompat ke blok kegagalan (`mov eax, 0`).
