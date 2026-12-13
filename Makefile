CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -Werror -g
PREFIX = /usr/local
BIN_DIR = $(PREFIX)/bin

.PHONY: all clean test install uninstall

all: luhnatic

luhnatic: cli_main.o luhnatic.o
	$(CC) $(CFLAGS) $^ -o $@

test_luhnatic: luhnatic.o test_luhnatic.o
	$(CC) $(CFLAGS) $^ -o $@

%.o: %.c luhnatic.h
	$(CC) $(CFLAGS) -c $<

test: test_luhnatic
	./test_luhnatic

clean:
	rm -f luhnatic test_luhnatic *.o

install: luhnatic
	install -d $(BIN_DIR)
	install -m 755 luhnatic $(BIN_DIR)/luhnatic

uninstall:
	rm -f $(BIN_DIR)/luhnatic
