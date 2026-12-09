CC = gcc
SRC = $(wildcard src/*.c)

jed: $(SRC)
	$(CC) -o jed $(SRC) -lncurses

clean:
	rm -f jed

.PHONY: clean
