#include <ncurses.h>
#include "file.h"
#include "editor.h"
#include "terminal.h"
#include "gapbuffer.h"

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
    ed->cursor = ed->gb->text_size;
    if (ed->cursor > 0 && get_char(ed->gb, ed->cursor - 1) == '\n'){
        ed->cursor--;
    }
    Mode mode = NORMAL;

    initscr(); raw(); noecho(); keypad(stdscr, TRUE); set_escdelay(25);
    set_cursor_shape(mode);

    while(1){
        erase();
        render_status_bar(ed, mode, argv[1]); 
        render_buffer(ed, mode);
        int ch = getch();
        if (mode == NORMAL && ch == 'q') break;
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
