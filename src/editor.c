#include "editor.h"
#include "gapbuffer.h"
#include <stddef.h>
#include <stdbool.h>
#include <ctype.h>

#define MIN(a, b) (((a) < (b)) ? (a) : (b))

CharType classify(char c){
    if (isspace((char)c)) return WHITESPACE;
    if (isalnum((char)c) || c == '_') return LETTER;
    return OTHER;
};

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

size_t get_cursor_line(Editor* ed){
    size_t line = 0;
    for (size_t i = 0; i < ed->cursor; i++){
        if (get_char(ed->gb, i) == '\n') line++;
    }
    return line;
}

size_t get_cursor_column(Editor* ed){

    size_t col = ed->cursor - line_start(ed->gb, ed->cursor);
    return col;
}

void scroll_to_cursor(Editor* ed, size_t text_rows){
    size_t cl = get_cursor_line(ed);
    if (cl < ed->top_row) ed->top_row = cl;
    else if (cl >= ed->top_row + text_rows) ed->top_row = cl - text_rows + 1;
}

void insert_char_editor(Editor* ed, char c){
    insert_char(ed->gb, c, ed->cursor);
    ed->cursor++;
}

void backspace(Editor* ed){
    if (ed->cursor == 0) return;
    delete_char(ed->gb, ed->cursor - 1);
    ed->cursor--;
}

void delete_(Editor* ed){
    if (ed->cursor >= ed->gb->text_size) return;
    delete_char(ed->gb, ed->cursor);
}

void delete_line(Editor* ed){
    size_t start = line_start(ed->gb, ed->cursor);
    size_t end = line_end(ed->gb, ed->cursor);

    if (end < ed->gb->text_size) end++;
    else if (start > 0) start--;

    delete_range(ed->gb, start, end);
    ed->cursor = start;
}

void delete_word(Editor* ed){
    size_t start = ed->cursor;
    move_to_start_next_word(ed);
    delete_range(ed->gb, start, ed->cursor);
    ed->cursor = start;
}

void replace(Editor* ed, char c){
    replace_char(ed->gb, c, ed->cursor);
}

void move_left(Editor* ed){
    if (ed->multiplier == 0) ed->multiplier = 1;
    for (size_t i = 0; i < ed->multiplier; i++){
        if (ed->cursor > 0) {
            ed->cursor--;   
        }
    }
    ed->desired_col = get_cursor_column(ed);
}

void move_right(Editor* ed){
    if (ed->multiplier == 0) ed->multiplier = 1;
    for (size_t i = 0; i < ed->multiplier; i++){
        if (ed->cursor < ed->gb->text_size){
            ed->cursor++;
        }
    }
    ed->desired_col = get_cursor_column(ed);
}

void move_up(Editor* ed){
    if (ed->multiplier == 0) ed->multiplier = 1;
    for (size_t i = 0; i < ed->multiplier; i++){
        size_t curr_line_start = line_start(ed->gb, ed->cursor);
        if (curr_line_start == 0) return;

        size_t prev_line_start = line_start(ed->gb, curr_line_start - 1);
        size_t prev_line_end = curr_line_start - 1;
        size_t new_cursor = prev_line_start + ed->desired_col;

        ed->cursor = MIN(new_cursor, prev_line_end);
    }
}

void move_down(Editor* ed){
    if (ed->multiplier == 0) ed->multiplier = 1;
    for (size_t i = 0; i < ed->multiplier; i++){
        size_t curr_line_end = line_end(ed->gb, ed->cursor);
        if (curr_line_end == ed->gb->text_size) return;
        
        size_t next_line_start = curr_line_end + 1;
        size_t next_line_end = line_end(ed->gb, next_line_start);
        size_t new_cursor = next_line_start + ed->desired_col;

        ed->cursor = MIN(new_cursor, next_line_end);
    }
}

// D
void move_to_line_start(Editor* ed){
    ed->cursor = line_start(ed->gb, ed->cursor);
}

// K
void move_to_line_end(Editor* ed){
    ed->cursor = line_end(ed->gb, ed->cursor);
}

// F
void move_to_file_start(Editor* ed){
    ed->cursor = 0;
}

// J
void move_to_file_end(Editor* ed){
    ed->cursor = ed->gb->text_size;
}

// l
void move_to_start_next_word(Editor* ed){
    size_t len = ed->gb->text_size;
    size_t i = ed->cursor;
    if (i >= len) return;
    
    CharType start = classify(get_char(ed->gb, i));
    if (start != WHITESPACE){
        while (i < len && classify(get_char(ed->gb, i)) == start) i++;
    }

    while (i < len && classify(get_char(ed->gb, i)) == WHITESPACE) i++;

    ed->cursor = i;
}

// L
void move_to_end_curr_word(Editor* ed){
    size_t i = ed->cursor;
    size_t len = ed->gb->text_size;
    if (i + 1 >= len) return;
    
    i++;
    while (i < len && classify(get_char(ed->gb, i)) == WHITESPACE) i++;
    if (i >= len) return;

    CharType type = classify(get_char(ed->gb, i));
    while (i + 1 < len && classify(get_char(ed->gb, i + 1)) == type) i++;
    
    ed->cursor = i;
}

// s
void move_to_start_curr_word(Editor* ed) {
    size_t i = ed->cursor;
    if (i == 0) return;

    i--;
    while (i > 0 && classify(get_char(ed->gb, i)) == WHITESPACE) i--;

    CharType type = classify(get_char(ed->gb, i));
    while (i > 0 && classify(get_char(ed->gb, i - 1)) == type) i--;

    ed->cursor = i;
}

// S
void move_to_end_prev_word(Editor* ed){
    size_t i = ed->cursor;
    if (i == 0) return;

    CharType type = classify(get_char(ed->gb, i));
    while (i > 0 && classify(get_char(ed->gb, i)) == type) i--;

    while (i > 0 && classify(get_char(ed->gb, i)) == WHITESPACE) i--;

    ed->cursor = i;
}
