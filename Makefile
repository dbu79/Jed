CC = gcc
SRC = $(wildcard src/*.c)

main: $(SRC)
	$(CC) -o main $(SRC) -lncurses

clean:
	rm -f main

.PHONY: clean
