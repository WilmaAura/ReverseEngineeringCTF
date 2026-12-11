CC = gcc
CFLAGS = -O0 -Wall -Wextra

all: ../dist/lab_gdb ../dist/lab_gdb_debug

../dist:
	mkdir -p ../dist

../dist/lab_gdb: lab_gdb.c | ../dist
	$(CC) $(CFLAGS) -o $@ $<

../dist/lab_gdb_debug: lab_gdb.c | ../dist
	$(CC) $(CFLAGS) -g -o $@ $<

clean:
	rm -f ../dist/lab_gdb ../dist/lab_gdb_debug

.PHONY: all clean
