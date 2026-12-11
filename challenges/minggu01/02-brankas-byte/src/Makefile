CC = gcc
CFLAGS = -O0 -Wall -Wextra

all: ../dist/brankas-byte

../dist:
	mkdir -p ../dist

../dist/brankas-byte: main.c | ../dist
	$(CC) $(CFLAGS) -o $@ $<
	strip --strip-all $@

clean:
	rm -f ../dist/brankas-byte

.PHONY: all clean
