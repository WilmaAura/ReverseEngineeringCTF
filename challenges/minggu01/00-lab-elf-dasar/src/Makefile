CC = gcc
CFLAGS = -O0 -Wall -Wextra

all: ../dist/lab_unstripped ../dist/lab_stripped

../dist:
	mkdir -p ../dist

../dist/lab_unstripped: lab_elf.c | ../dist
	$(CC) $(CFLAGS) -o $@ $<

../dist/lab_stripped: ../dist/lab_unstripped
	cp $< $@
	strip --strip-all $@

clean:
	rm -f ../dist/lab_unstripped ../dist/lab_stripped

.PHONY: all clean
