CC = gcc
CFLAGS = -O0 -Wall -Wextra

all: ../dist/catatan-rahasia

../dist:
	mkdir -p ../dist

../dist/catatan-rahasia: main.c | ../dist
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f ../dist/catatan-rahasia

.PHONY: all clean
