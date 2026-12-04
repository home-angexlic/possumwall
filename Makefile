CC ?= cc
CFLAGS ?= -O2 -Wall -Wextra -std=c17
PREFIX ?= /usr

all: possumwall
possumwall: src/main.c
	$(CC) $(CFLAGS) -o $@ $<
install: possumwall
	install -Dm755 possumwall $(DESTDIR)$(PREFIX)/bin/possumwall
	install -Dm755 tools/possumwall-colors $(DESTDIR)$(PREFIX)/bin/possumwall-colors
clean:
	rm -f possumwall
.PHONY: all install clean
