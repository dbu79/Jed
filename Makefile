main: main.c
	gcc -o main main.c editor.c file.c terminal.c gapbuffer.c colors.c -lncurses

