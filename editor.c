#include "editor.h"
#include "gapbuffer.h"

size_t line_start(GapBuffer* gb, size_t location){
    while (location > 0 && get_char(gb, location - 1) != '\n') location--;
    return location;
}
size_t line_end(GapBuffer* gb, size_t location){
    while (location < gb->text_size && get_char(gb, location) != '\n') location++;
    return location;
}

size_t count_lines(GapBuffer* gb){
    size_t count = 1;
    for (size_t i = 0; i < gb->text_size; i++){
        if (get_char(gb, i) == '\n'){
            count++;
        }
    }
    return count;
}


void move_left(Editor* ed);
void move_right(Editor* ed);
void move_up(Editor* ed);
void move_down(Editor* ed);
