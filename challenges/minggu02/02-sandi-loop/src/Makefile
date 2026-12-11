CC = gcc
CFLAGS = -O0 -Wall -Wextra

all: ../dist/sandi-loop

../dist:
	mkdir -p ../dist

../dist/sandi-loop: main.c | ../dist
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f ../dist/sandi-loop

.PHONY: all clean
