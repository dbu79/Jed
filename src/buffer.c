#include <stdbool.h>
#include "buffer.h"
#include "gapbuffer.h"
#include <stddef.h>
#include <ctype.h>

#define MIN(a, b) (((a) < (b)) ? (a) : (b))

void free_buffer(Buffer* buf){
    if (!buf) return;
    free_gapbuffer(buf->gb);
    free_lex(buf->tokens);
    free(buf);
}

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

size_t get_cursor_line(Buffer* buf){
    size_t line = 0;
    for (size_t i = 0; i < buf->cursor; i++){
        if (get_char(buf->gb, i) == '\n') line++;
    }
    return line;
}

size_t get_cursor_column(Buffer* buf){

    size_t col = buf->cursor - line_start(buf->gb, buf->cursor);
    return col;
}

void scroll_to_cursor(Buffer* buf, size_t text_rows){
    size_t cl = get_cursor_line(buf);
    if (cl < buf->top_row) buf->top_row = cl;
    else if (cl >= buf->top_row + text_rows) buf->top_row = cl - text_rows + 1;
}

void insert_char_buffer(Buffer* buf, char c){
    insert_char(buf->gb, c, buf->cursor);
    buf->cursor++;
    if (!buf->edited) buf->edited = true;
}

void backspace(Buffer* buf){
    if (buf->cursor == 0) return;
    delete_char(buf->gb, buf->cursor - 1);
    buf->cursor--;
}

void delete_(Buffer* buf){
    if (buf->cursor >= buf->gb->text_size) return;
    delete_char(buf->gb, buf->cursor);
}

void delete_line(Buffer* buf){
    size_t start = line_start(buf->gb, buf->cursor);
    size_t end = line_end(buf->gb, buf->cursor);

    if (end < buf->gb->text_size) end++;
    else if (start > 0) start--;

    delete_range(buf->gb, start, end);
    buf->cursor = start;
}

void delete_word(Buffer* buf){
    size_t start = buf->cursor;
    move_to_start_next_word(buf);
    delete_range(buf->gb, start, buf->cursor);
    buf->cursor = start;
}

void replace(Buffer* buf, char c){
    replace_char(buf->gb, c, buf->cursor);
}

void move_left(Buffer* buf){
    if (buf->multiplier == 0) buf->multiplier = 1;
    for (size_t i = 0; i < buf->multiplier; i++){
        if (buf->cursor > 0) {
            buf->cursor--;   
        }
    }
    buf->desired_col = get_cursor_column(buf);
}

void move_right(Buffer* buf){
    if (buf->multiplier == 0) buf->multiplier = 1;
    for (size_t i = 0; i < buf->multiplier; i++){
        if (buf->cursor < buf->gb->text_size){
            buf->cursor++;
        }
    }
    buf->desired_col = get_cursor_column(buf);
}

void move_up(Buffer* buf){
    if (buf->multiplier == 0) buf->multiplier = 1;
    for (size_t i = 0; i < buf->multiplier; i++){
        size_t curr_line_start = line_start(buf->gb, buf->cursor);
        if (curr_line_start == 0) return;

        size_t prev_line_start = line_start(buf->gb, curr_line_start - 1);
        size_t prev_line_end = curr_line_start - 1;
        size_t new_cursor = prev_line_start + buf->desired_col;

        buf->cursor = MIN(new_cursor, prev_line_end);
    }
}

void move_down(Buffer* buf){
    if (buf->multiplier == 0) buf->multiplier = 1;
    for (size_t i = 0; i < buf->multiplier; i++){
        size_t curr_line_end = line_end(buf->gb, buf->cursor);
        if (curr_line_end == buf->gb->text_size) return;
        
        size_t next_line_start = curr_line_end + 1;
        size_t next_line_end = line_end(buf->gb, next_line_start);
        size_t new_cursor = next_line_start + buf->desired_col;

        buf->cursor = MIN(new_cursor, next_line_end);
    }
}

// D
void move_to_line_start(Buffer* buf){ 
    buf->cursor = line_start(buf->gb, buf->cursor);
}

// K
void move_to_line_end(Buffer* buf){
    buf->cursor = line_end(buf->gb, buf->cursor);
}

// F
void move_to_file_start(Buffer* buf){
    buf->cursor = 0;
}

// J
void move_to_file_end(Buffer* buf){
    buf->cursor = buf->gb->text_size;
}

// l
void move_to_start_next_word(Buffer* buf){
    size_t len = buf->gb->text_size;
    size_t i = buf->cursor;
    if (i >= len) return;
    
    CharType start = classify(get_char(buf->gb, i));
    if (start != WHITESPACE){
        while (i < len && classify(get_char(buf->gb, i)) == start) i++;
    }

    while (i < len && classify(get_char(buf->gb, i)) == WHITESPACE) i++;

    buf->cursor = i;
}

// L
void move_to_end_curr_word(Buffer* buf){
    size_t i = buf->cursor;
    size_t len = buf->gb->text_size;
    if (i + 1 >= len) return;
    
    i++;
    while (i < len && classify(get_char(buf->gb, i)) == WHITESPACE) i++;
    if (i >= len) return;

    CharType type = classify(get_char(buf->gb, i));
    while (i + 1 < len && classify(get_char(buf->gb, i + 1)) == type) i++;
    
    buf->cursor = i;
}

// s
void move_to_start_curr_word(Buffer* buf) {
    size_t i = buf->cursor;
    if (i == 0) return;

    i--;
    while (i > 0 && classify(get_char(buf->gb, i)) == WHITESPACE) i--;

    CharType type = classify(get_char(buf->gb, i));
    while (i > 0 && classify(get_char(buf->gb, i - 1)) == type) i--;

    buf->cursor = i;
}

// S
void move_to_end_prev_word(Buffer* buf){
    size_t i = buf->cursor;
    if (i == 0) return;

    CharType type = classify(get_char(buf->gb, i));
    while (i > 0 && classify(get_char(buf->gb, i)) == type) i--;

    while (i > 0 && classify(get_char(buf->gb, i)) == WHITESPACE) i--;

    buf->cursor = i;
}
