#include <ncurses.h>
#include "file.h"
#include "buffer.h"
#include "terminal.h"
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

    GapBuffer* gb = create_buffer(128);

    if (!load_file(gb, argv[1])){
        free_buffer(gb);
        return 1;
    }

    Buffer* buf =  calloc(1, sizeof(Buffer));
    buf->gb = gb;
    buf->cursor = 0;
    buf->top_row = 0;
    buf->filename = argv[1];
    buf->tokens = calloc(1, sizeof(TokenArray));
    lex(buf->gb, buf->tokens);

    const char* extension = strrchr(buf->filename, '.');
    Mode mode = NORMAL;

    initscr(); raw(); noecho(); keypad(stdscr, TRUE); set_escdelay(25);
    set_cursor_shape(mode);
    
    if (has_colors() == FALSE){
        free_buffer(buf->gb);
        free(buf);
        endwin();
        printf("Your terminal does not support color\n");
        exit(1);
    }

    while(!buf->quit){
        int rows, cols;
        getmaxyx(stdscr, rows, cols);
        scroll_to_cursor(buf, rows - 2);
        erase();
        render_line_numbers(buf);
        render_status_bar(buf, &mode); 
        render_command_line(buf, &mode);
        (extension != NULL && (strcmp(extension, ".c") == 0) || strcmp(extension, ".h") == 0) ? render_buffer_in_c(buf, &mode) : render_buffer(buf, &mode);
        lex(buf->gb, buf->tokens);
        int ch = getch();
        Mode prev = mode;
        handle_key(buf, &mode, ch);
        if (mode != prev) set_cursor_shape(mode);
        refresh();
    }
    
    free_buffer(buf->gb);
    free(buf);
    free_lex(buf->tokens);
    endwin();
    return 0;
}
