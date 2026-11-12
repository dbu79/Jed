#include <unistd.h>
#include <ncurses.h>
// #include "stdlib.h"
#include "file.h"
// #include "editor.h"
#include "terminal.h"

int main(int argc, char** argv){
    if (argc < 2){
        printf("Usage: ./main <filename>\n");
        return 1;
    }      

    GapBuffer* gb = create_buffer(128);

    if (!load_file(gb, argv[1])){
        free_buffer(gb);
        return 1;
    }
    int ch;

    initscr();
    raw();
    keypad(stdscr, TRUE);
    noecho();

    render_buffer(gb);
    int row, col;
    getmaxyx(stdscr, row, col);

    for (;;){
        ch = getch();
        addch(ch);
    }
    endwin();
    return 0;
}
