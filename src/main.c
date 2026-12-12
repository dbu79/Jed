#include <ncurses.h>
#include "file.h"
#include "buffer.h"
#include "editor.h"
#include "terminal/terminal.h"
#include "gapbuffer.h"
#include <string.h>
#include <stdio.h>

// To Do 
// Multiple files [ ]
// File tree [ ]

int main(int argc, char** argv){
    if (argc < 2){
        printf("Usage: ./main <filename>\n");
        return 1;
    }      
    
    Buffer* buf = open_buffer(argv[1]);

    Editor* ed = calloc(1, sizeof(Editor));
    
    add_buffer(ed, buf);

    const char* extension = strrchr(buf->filename, '.');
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
        int rows, cols;
        getmaxyx(stdscr, rows, cols);
        scroll_to_cursor(ed->bufs[0], rows - 2);
        erase();
        render_buffer_line(ed->bufs[0]);
        render_line_numbers(ed->bufs[0]);
        render_status_bar(ed->bufs[0], &mode); 
        render_command_line(ed->bufs[0], &mode);
        (extension != NULL && (strcmp(extension, ".c") == 0) || strcmp(extension, ".h") == 0) ? render_buffer_in_c(buf, &mode) : render_buffer(buf, &mode);
        lex(ed->bufs[0]->gb, ed->bufs[0]->tokens);
        int ch = getch();
        Mode prev = mode;
        handle_key(ed->bufs[0], &mode, ch);
        if (mode != prev) set_cursor_shape(mode);
        refresh();
    }
    
    free_buffer(buf);
    endwin();
    return 0;
}
