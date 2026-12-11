CC = gcc
CFLAGS = -O0 -Wall -Wextra

all: ../dist/tangkap-dekripsi

../dist:
	mkdir -p ../dist

../dist/tangkap-dekripsi: main.c | ../dist
	$(CC) $(CFLAGS) -o $@ $<
	strip --strip-all $@

clean:
	rm -f ../dist/tangkap-dekripsi

.PHONY: all clean
