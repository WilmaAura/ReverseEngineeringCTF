# Hints — Brankas Byte

1. Periksa header dan status simbol binary dengan `file` serta daftar section melalui `readelf -S`; jangan bergantung pada `strings` saja.
2. Amati isi mentah section `.rodata` dalam tampilan hex (`objdump -s -j .rodata` atau `xxd`) untuk menemukan blok byte non-ASCII yang tidak biasa.
3. Pertimbangkan transformasi bitwise sederhana yang bersifat bolak-balik (*self-inverse*) antara karakter ASCII input dan byte pembanding di memori.
