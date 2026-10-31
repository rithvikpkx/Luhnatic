CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -Werror -g
PREFIX = /usr/local
BIN_DIR = $(PREFIX)/bin

all: luhnatic

luhnatic: cli_main.o luhnatic.o
	$(CC) $(CFLAGS) $^ -o $@

%.o: %.c luhnatic.h
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f luhnatic *.o

install: luhnatic
	install -d $(BIN_DIR)
	install -m 755 luhnatic $(BIN_DIR)/luhnatic

uninstall:
	rm -rf $(BIN_DIR)/luhnatic
