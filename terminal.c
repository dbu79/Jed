#include <ncurses.h>
#include <stdio.h>
#include "terminal.h"

void render_buffer(GapBuffer* gb){
    for (size_t i = 0; i < gb->text_size; i++){
        char c = get_char(gb, i);
        addch(c);
    }
}
