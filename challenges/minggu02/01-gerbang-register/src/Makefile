CC = gcc
CFLAGS = -O0 -Wall -Wextra

all: ../dist/gerbang-register

../dist:
	mkdir -p ../dist

../dist/gerbang-register: main.c | ../dist
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f ../dist/gerbang-register

.PHONY: all clean
