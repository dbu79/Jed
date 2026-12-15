CC      = gcc
CFLAGS  = -Wall -Wextra -O2
LDLIBS  = -lncurses

PREFIX ?= $(HOME)/.local
BINDIR  = $(DESTDIR)$(PREFIX)/bin

SRC = $(shell find src -name '*.c')
OBJ = $(SRC:src/%.c=build/%.o)

jed: $(OBJ)
	$(CC) -o $@ $(OBJ) $(LDLIBS)

build/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

install: jed
	install -d $(BINDIR)
	install -m 755 jed $(BINDIR)/jed

uninstall:
	rm -f $(BINDIR)/jed

clean:
	rm -rf build jed

-include $(OBJ:.o=.d)

.PHONY: install uninstall clean
