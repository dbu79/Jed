#include <ncurses.h>
#include "file.h"
#include "buffer.h"
#include "editor.h"
#include "terminal/render.h"
#include "gapbuffer.h"
#include <string.h>
#include <stdio.h>

// To Do 
// Multiple files [ ]
// - Fix filename on opening file from cmd line
// File tree [ ]

int main(int argc, char** argv){
    if (argc < 2){
        printf("Usage: jed <filename>\n");
        return 1;
    }      
    
    Buffer* buf = open_buffer(argv[1]);

    Editor* ed = calloc(1, sizeof(Editor));
    
    add_buffer(ed, buf);

    Mode mode = NORMAL;

    initscr(); raw(); noecho(); keypad(stdscr, TRUE); set_escdelay(25);
    set_cursor_shape(mode);
    
    if (has_colors() == FALSE){
        free_gapbuffer(buf->gb);
        free(buf);
        endwin();
        printf("Your terminal does not support color\n");
        exit(1);
    }
    
    while(!ed->quit){
        size_t i = ed->current;
        int rows, cols;
        getmaxyx(stdscr, rows, cols);
        scroll_to_cursor(ed->bufs[i], rows - 2);
        erase();
        render(ed, ed->bufs[i], &mode);
        int ch = getch();
        Mode prev = mode;
        handle_key(ed, ed->bufs[i], &mode, ch);
        if (mode != prev) set_cursor_shape(mode);
        refresh();
    }
    
    free_editor(ed);
    endwin();
    return 0;
}
