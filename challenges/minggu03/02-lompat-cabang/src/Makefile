CC = gcc
CFLAGS = -O0 -Wall -Wextra

all: ../dist/lompat-cabang

../dist:
	mkdir -p ../dist

../dist/lompat-cabang: main.c | ../dist
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f ../dist/lompat-cabang

.PHONY: all clean
