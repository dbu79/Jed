#include <ncurses.h>
#include "file.h"
#include "editor.h"
#include "terminal.h"
#include "gapbuffer.h"

// To Do 
// Command Line [ ]
// Syntax Highlighting [ ]
// Delete key [ ]
// Visual Mode [ ]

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

    Editor* ed =  calloc(1, sizeof(Editor));
    ed->gb = gb;
    ed->cursor = 0;
    ed->top_row = 0;
    ed->filename = argv[1];
    Mode mode = NORMAL;

    initscr(); raw(); noecho(); keypad(stdscr, TRUE); set_escdelay(25);
    set_cursor_shape(mode);
    
    if (has_colors() == FALSE){
        free_buffer(ed->gb);
        free(ed);
        endwin();
        printf("Your terminal does not support color\n");
        exit(1);
    }

    while(!ed->quit){
        int rows, cols;
        getmaxyx(stdscr, rows, cols);
        scroll_to_cursor(ed, rows - 1);
        bkgd(COLOR_PAIR(1));
        erase();
        render_line_numbers(ed);
        render_status_bar(ed, mode, argv[1]); 
        render_command_line(ed, &mode);
        render_buffer(ed);
        int ch = getch();
        Mode prev = mode;
        handle_key(ed, &mode, ch);
        if (mode != prev) set_cursor_shape(mode);
        refresh();
    }
    
    free_buffer(ed->gb);
    free(ed);
    endwin();
    return 0;
}
