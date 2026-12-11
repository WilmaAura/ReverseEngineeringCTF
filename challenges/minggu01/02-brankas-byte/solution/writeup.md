# Writeup Konseptual — Brankas Byte

Data pembanding disimpan sebagai array byte yang telah ditransformasi di section `.rodata`, sehingga seluruh nilainya berada di luar rentang ASCII printable dan terlewati oleh heuristik `strings`. Pemulihan dilakukan secara konseptual dengan memetakan offset blok byte mentah pada `.rodata`, lalu menerapkan operasi kebalikan yang simetris terhadap setiap byte pembanding.
