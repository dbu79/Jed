#include <ncurses.h>
#include "file.h"
#include "buffer.h"
#include "editor.h"
#include "explorer.h"
#include "terminal/render.h"
#include "gapbuffer.h"
#include <string.h>
#include <stdio.h>

int main(int argc, char** argv){
    if (argc < 2){
        printf("Usage: jed <filename>\n");
        return 1;
    }      
    
    Buffer* buf = open_buffer(argv[1]);

    Editor* ed = calloc(1, sizeof(Editor));

    add_buffer(ed, buf);
    
    Explorer* ex = calloc(1, sizeof(Explorer));
    load_directories(ex, ".");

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
        int rows = getmaxy(stdscr);
        scroll_to_cursor(ed->bufs[i], rows - 2);
        erase();
        render(ed, ed->bufs[i], ex, &mode);
        int ch = getch();
        Mode prev = mode;
        handle_key(ed, ed->bufs[i], &mode, ch, ex);
        if (mode != prev) set_cursor_shape(mode);
        refresh();
    }
    
    free_editor(ed);
    free_explorer(ex);
    endwin();
    return 0;
}
