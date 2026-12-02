CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -pedantic -Iinclude
SRC = src/main.c src/menu.c src/event.c src/transaksi.c src/laporan.c src/storage.c

all:
	$(CC) $(CFLAGS) $(SRC) -o tiketkonser.exe

run: all
	./tiketkonser.exe

clean:
	rm -f tiketkonser.exe

.PHONY: all run clean
