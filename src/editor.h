#ifndef EDITOR_H
#define EDITOR_H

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
    char cmd;
    size_t anchor; 
    TokenArray* tokens;
} Editor; 

typedef enum { WHITESPACE, LETTER, OTHER } CharType;
CharType classify(char c);

size_t line_start(GapBuffer* gb, size_t location);
size_t line_end(GapBuffer* gb, size_t location);
size_t count_lines(GapBuffer* gb);
size_t get_cursor_line(Editor* ed);
size_t get_cursor_column(Editor* ed);

void scroll_to_cursor(Editor* ed, size_t text_rows);

void insert_char_editor(Editor* ed, char c);
void replace(Editor* ed, char c);

// Deleting Actions
void backspace(Editor* ed);
void delete_(Editor* ed);
void delete_line(Editor* ed);
void delete_word(Editor* ed);

// General Movements
void move_left(Editor* ed);
void move_right(Editor* ed);
void move_up(Editor* ed);
void move_down(Editor* ed);
void move_to_line_start(Editor* ed);
void move_to_line_end(Editor* ed);
void move_to_file_start(Editor* ed);
void move_to_file_end(Editor* ed);
void move_to_start_next_word(Editor* ed);
void move_to_end_curr_word(Editor* ed);
void move_to_start_curr_word(Editor* ed);
void move_to_end_prev_word(Editor* ed);

#endif // EDITOR_H

