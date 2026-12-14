#ifndef BUFFER_H
#define BUFFER_H

#include "stdlib.h"
#include "gapbuffer.h"
#include "lex.h"

typedef struct {
    GapBuffer* gb;
    size_t cursor; 
    size_t desired_col;
    size_t multiplier;
    int top_row; 
    int pending_key;
    int quit;
    const char* filename;
    char cmd[128];
    size_t cmd_len;
    size_t anchor; 
    bool edited;
    TokenArray* tokens;
} Buffer; 

typedef enum { WHITESPACE, LETTER, OTHER } CharType;
CharType classify(char c);

void free_buffer(Buffer* buf);

size_t line_start(GapBuffer* gb, size_t location);
size_t line_end(GapBuffer* gb, size_t location);
size_t count_lines(GapBuffer* gb);
size_t get_cursor_line(Buffer* buf);
size_t get_cursor_column(Buffer* buf);

void scroll_to_cursor(Buffer* buf, size_t text_rows);

void insert_char_buffer(Buffer* buf, char c);
void replace(Buffer* buf, char c);

// Deleting Actions
void backspace(Buffer* buf);
void delete_(Buffer* buf);
void delete_line(Buffer* buf);
void delete_word(Buffer* buf);

// General Movements
void move_left(Buffer* buf);
void move_right(Buffer* buf);
void move_up(Buffer* buf);
void move_down(Buffer* buf);
void move_to_line_start(Buffer* buf);
void move_to_line_end(Buffer* buf);
void move_to_file_start(Buffer* buf);
void move_to_file_end(Buffer* buf);
void move_to_start_next_word(Buffer* buf);
void move_to_end_curr_word(Buffer* buf);
void move_to_start_curr_word(Buffer* buf);
void move_to_end_prev_word(Buffer* buf);

#endif // BUFFER_H

