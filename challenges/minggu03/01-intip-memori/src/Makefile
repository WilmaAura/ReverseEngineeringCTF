CC = gcc
CFLAGS = -O0 -Wall -Wextra

all: ../dist/intip-memori

../dist:
	mkdir -p ../dist

../dist/intip-memori: main.c | ../dist
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f ../dist/intip-memori

.PHONY: all clean
