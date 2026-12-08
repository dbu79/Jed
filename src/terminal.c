#include <ncurses.h>
#include <stdio.h>
#include "terminal.h"
#include "editor.h"
#include "file.h"
#include "colors.h"
#include "lex.h"
#include <string.h>
#include <ctype.h>

#define OFFSET 5

static int digits(int n){
    int d = 1;
    while (n >= 10){
        n /= 10;
        ++d;
    }
    return d;
}

void render_buffer(Editor* ed, Mode* mode){
    bkgd(COLOR_PAIR(1));
    move(0, 0);
    int rows, cols;
    getmaxyx(stdscr, rows, cols);
    int y = 0, x = OFFSET; // Draw position
    int cy = 0, cx = OFFSET; // Cursor position

    size_t start = 0, end = 0; 
    int visual = (*mode == VISUAL);
    if (visual){
        start = ed->anchor < ed->cursor ? ed->anchor : ed->cursor;
        end = ed->anchor < ed->cursor ? ed->cursor : ed->anchor;
    }

    for (size_t i = 0; i <= ed->gb->text_size; i++){
        if (i == ed->cursor){
            cy = y - ed->top_row;
            cx = x;
            if (cx >= cols) cx = cols - 1;
        }
        if (i == ed->gb->text_size) break;
        char c = get_char(ed->gb, i);

        int selected = visual && i >= start && i <= end;
        if (selected) attron(COLOR_PAIR(4));
        if (c == '\n'){
            y++;
            x = OFFSET;
            if (selected) attroff(COLOR_PAIR(4));
            if (y - ed->top_row >= rows - 2) break;
        } else if (x < cols){
            mvaddch(y - ed->top_row, x, c);
            x++;
            if (selected) attroff(COLOR_PAIR(4));
        } else if (y >= ed->top_row){}
        else {
            x++;
            if (selected) attroff(COLOR_PAIR(4));
        }
    }
    move(cy, cx);
}

void render_buffer_in_c(Editor* ed, Mode* mode){
    move(0, 0);
    int rows, cols;
    getmaxyx(stdscr, rows, cols);
    int y = 0, x = OFFSET; // Draw position
    int cy = 0, cx = OFFSET; // Cursor position

    TokenArray* tk = ed->tokens;
    size_t t = 0;

    size_t start = 0, end = 0; 
    int visual = (*mode == VISUAL);
    if (visual){
        start = ed->anchor < ed->cursor ? ed->anchor : ed->cursor;
        end = ed->anchor < ed->cursor ? ed->cursor : ed->anchor;
    }

    for (size_t i = 0; i <= ed->gb->text_size; i++){
        if (i == ed->cursor){
            cy = y - ed->top_row;
            cx = x;
            if (cx >= cols) cx = cols - 1;
        }
        if (i == ed->gb->text_size) break;

        while (t < tk->count && i >= tk->tokens[t].start + tk->tokens[t].length) t++;

        char c = get_char(ed->gb, i);

        if (c == '\n'){
            y++;
            x = OFFSET;
            if (y - ed->top_row >= rows - 2) break;
            continue;
        }

        if (y >= ed->top_row && x < cols){
            int pair = 1;
            if (t < tk->count && i >= tk->tokens[t].start)
                pair = get_token_color(tk->tokens[t].type);
            if (visual && i >= start && i <= end)
                pair = 7;            

            mvaddch(y - ed->top_row, x, (chtype)c | COLOR_PAIR(pair));
        }
        x++;
    }
    move(cy, cx);
}

void render_status_bar(Editor* ed, Mode* mode){
    int rows, cols;
    getmaxyx(stdscr, rows, cols);
    
    init_colors();

    mvhline(rows - 2, 0, ' ', cols);

    attron(COLOR_PAIR(2));
    mvprintw(rows - 2, 1, "%s", 
            *mode == INSERT ? "-- INSERT --" 
            : *mode == COMMAND ? "-- COMMAND --" 
            : *mode == VISUAL ? "-- VISUAL --"  
            : "-- NORMAL --");
    attroff(COLOR_PAIR(2));

    int cy, cx;
    get_screen_position(ed, &cy, &cx);
    mvprintw(rows - 2, 16, "[ %d : %d ]", cx, cy);

    int len = strlen(ed->filename);
    mvprintw(rows - 2, cols - len - 1, "%s", ed->filename);
}

void render_line_numbers(Editor* ed){
    int rows, cols;
    getmaxyx(stdscr, rows, cols);
    int max_rows = rows - 2;

    int count = 1;
    for (size_t i = 0; i < ed->gb->text_size; i++)
        if (get_char(ed->gb, i) == '\n') count++;

    int offset = digits(count) + 1;
    int cur_line = get_cursor_line(ed);

    for (int r = 0; r < max_rows; r++){
        int line = r + ed->top_row;
        if (line >= count) break;

        if (line == cur_line){
            attron(A_BOLD);
            mvprintw(r, 0, "%*d ", offset, line + 1);
            attroff(A_BOLD);
        } else {
            attron(A_DIM);
            mvprintw(r, 0, "%*d ", offset, abs(line - cur_line));
            attroff(A_DIM);
        }
    }
}

void render_command_line(Editor* ed, Mode* mode){
    if (*mode != COMMAND) return;
    int rows, cols;
    getmaxyx(stdscr, rows, cols);
    mvaddch(rows - 1, 1, ':');
    if (ed->cmd) addch(ed->cmd);
}

void get_screen_position(Editor* ed, int* y, int* x){
    *y = 0;
    *x = 0;

    for (size_t i = 0; i < ed->cursor; i++){
        char c = get_char(ed->gb, i);
        if (c == '\n'){
            (*y)++;
            *x = 0;
        } else {
            (*x)++;
        }
    }
}

void handle_insert(Editor* ed, Mode* mode, int ch){
    if (ch == 27) *mode = NORMAL;
    else if (ch == '\t'){
        for (int i = 0; i < 4; i++){
            insert_char_editor(ed, '\t');
        }
    } 
    else if (ch == KEY_BACKSPACE) backspace(ed);
    else if (ch == 127) delete_(ed);
    else if (ch == KEY_ENTER || ch == '\n'){
        if (get_char(ed->gb, ed->cursor + 1) == '\t'){
            insert_char_editor(ed, '\n');
            for (int i = 0; i < 4; i++) insert_char_editor(ed, '\t');
        } else insert_char_editor(ed, '\n');
    } else if (ch == '\t') insert_char_editor(ed, '\t');
    else if (ch == KEY_UP) move_up(ed);
    else if (ch == KEY_DOWN) move_down(ed);
    else if (ch == KEY_LEFT) move_left(ed);
    else if (ch == KEY_RIGHT) move_right(ed);
    else if (ch >= 32 && ch < 127) insert_char_editor(ed, (char)ch);
}

void handle_normal(Editor* ed, Mode* mode, int ch){
    if (isdigit(ch)){
        ed->multiplier = (ed->multiplier * 10) + (ch - '0');
        return;
    }
    
    if (ed->pending_key){
        int first = ed->pending_key;
        ed->pending_key = 0;

        if (first == 'c'){
            switch (ch){
                case 'l': delete_line(ed); break;
                case 'w': delete_word(ed); break;
                case 'c': delete_(ed);
            }
        }
        ed->multiplier = 0;
        return;
    }

    switch (ch){
        case 'i': *mode = INSERT; break;
        case 'a': *mode = INSERT; move_right(ed); break;
        case 'r': *mode = REPLACE; break;
        case 'v': *mode = VISUAL; ed->anchor = ed->cursor; break;
        case 'd': move_left(ed); break;
        case 'j': move_up(ed); break;
        case 'f': move_down(ed); break;
        case 'k': move_right(ed); break;
        case 'K': move_to_line_end(ed); break;
        case 'D': move_to_line_start(ed); break;
        case 'J': move_to_file_start(ed); break;
        case 'F': move_to_file_end(ed); break;
        case 'l': move_to_start_next_word(ed); break;
        case 'L': move_to_end_curr_word(ed); break;
        case 's': move_to_start_curr_word(ed); break;
        case 'S': move_to_end_prev_word(ed); break;
        case 'c': ed->pending_key = ch; return;
        case ':': { *mode = COMMAND; ed->cmd = 0; return; }
    }
    ed->multiplier = 0;
}

void handle_replace(Editor* ed, Mode* mode, int ch){
    if (ch >= 32 && ch <= 126){
        replace(ed, (char)ch);
        *mode = NORMAL;
    } else *mode = NORMAL;
}

void handle_command(Editor* ed, Mode* mode, int ch){
    if (ch == 'w' || ch == 'q') ed->cmd = ch;
    else if (ch == '\n' && ed->cmd == 'w') save_to_file(ed->gb, ed->filename);
    else if (ch == '\n' && ed->cmd == 'q') ed->quit = 1;
    if (ch == '\n' || ch == 27){
        *mode = NORMAL;
        ed->cmd = 0;
    }
}

void handle_visual(Editor* ed, Mode* mode, int ch){
    if (ch == 27) { *mode = NORMAL; return; }
    if (isdigit(ch)){
        ed->multiplier = (ed->multiplier * 10) + (ch - '0');
        return;
    }
    switch(ch){
        case 'd': move_left(ed); break;
        case 'j': move_up(ed); break;
        case 'f': move_down(ed); break;
        case 'k': move_right(ed); break;
        case 'K': move_to_line_end(ed); break;
        case 'D': move_to_line_start(ed); break;
        case 'J': move_to_file_start(ed); break;
        case 'F': move_to_file_end(ed); break;
        case 'l': move_to_start_next_word(ed); break;
        case 'L': move_to_end_curr_word(ed); break;
        case 's': move_to_start_curr_word(ed); break;
        case 'S': move_to_end_prev_word(ed); break;
        case 'c': {
            size_t start = ed->anchor < ed->cursor ? ed->anchor : ed->cursor;
            size_t end = ed->anchor < ed->cursor ? ed->cursor : ed->anchor;
            delete_range(ed->gb, start, end + 1);
            ed->cursor = start;
            *mode = NORMAL;
            break;
            }
    }
    ed->multiplier = 0; 
    
}

void handle_key(Editor* ed, Mode* mode, int ch){
    size_t multiplier = 0; 
    if (*mode == INSERT){
        handle_insert(ed, mode, ch);
    } else if (*mode == REPLACE){
        handle_replace(ed, mode, ch);
    } else if (*mode == COMMAND){
        handle_command(ed, mode, ch);
    } else if (*mode == VISUAL){
        handle_visual(ed, mode, ch);
    } else {
        handle_normal(ed, mode, ch);
    }

if (*mode == NORMAL){
    if (ed->cursor > 0 && (get_char(ed->gb, ed->cursor) == '\n' ||
                           get_char(ed->gb, ed->cursor) == EOF) && get_char(ed->gb, ed->cursor - 1) != '\n'){
        ed->cursor--;
    }
}
}

void set_cursor_shape(Mode mode){
    printf("\033[%d q", mode == INSERT ? 6 : mode == REPLACE ? 4 : 2);
    fflush(stdout);
}
