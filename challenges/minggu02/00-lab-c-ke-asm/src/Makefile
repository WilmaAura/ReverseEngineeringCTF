CC = gcc
CFLAGS_BASE = -Wall -Wextra

all: ../dist/lab_O0 ../dist/lab_O2 ../dist/lab_O0.s

../dist:
	mkdir -p ../dist

../dist/lab_O0: lab_asm.c | ../dist
	$(CC) $(CFLAGS_BASE) -O0 -o $@ $<

../dist/lab_O2: lab_asm.c | ../dist
	$(CC) $(CFLAGS_BASE) -O2 -o $@ $<

../dist/lab_O0.s: lab_asm.c | ../dist
	$(CC) $(CFLAGS_BASE) -O0 -S -masm=intel -o $@ $<

clean:
	rm -f ../dist/lab_O0 ../dist/lab_O2 ../dist/lab_O0.s

.PHONY: all clean
