#include <ncurses.h>
#include <stdio.h>
#include "terminal.h"
#include "buffer.h"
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

void render_buffer(Buffer* buf, Mode* mode){
    bkgd(COLOR_PAIR(1));
    move(0, 0);
    int rows, cols;
    getmaxyx(stdscr, rows, cols);
    int y = 0, x = OFFSET; // Draw position
    int cy = 0, cx = OFFSET; // Cursor position

    size_t start = 0, end = 0; 
    int visual = (*mode == VISUAL);
    if (visual){
        start = buf->anchor < buf->cursor ? buf->anchor : buf->cursor;
        end = buf->anchor < buf->cursor ? buf->cursor : buf->anchor;
    }

    for (size_t i = 0; i <= buf->gb->text_size; i++){
        if (i == buf->cursor){
            cy = y - buf->top_row;
            cx = x;
            if (cx >= cols) cx = cols - 1;
        }
        if (i == buf->gb->text_size) break;
        char c = get_char(buf->gb, i);

        int selected = visual && i >= start && i <= end;
        if (selected) attron(COLOR_PAIR(4));
        if (c == '\n'){
            y++;
            x = OFFSET;
            if (selected) attroff(COLOR_PAIR(4));
            if (y - buf->top_row >= rows - 2) break;
        } else if (x < cols){
            mvaddch(y - buf->top_row, x, c);
            x++;
            if (selected) attroff(COLOR_PAIR(4));
        } else if (y >= buf->top_row){}
        else {
            x++;
            if (selected) attroff(COLOR_PAIR(4));
        }
    }
    move(cy, cx);
}

void render_buffer_in_c(Buffer* buf, Mode* mode){
    move(0, 0);
    int rows, cols;
    getmaxyx(stdscr, rows, cols);
    int y = 0, x = OFFSET; // Draw position
    int cy = 0, cx = OFFSET; // Cursor position

    TokenArray* tk = buf->tokens;
    size_t t = 0;

    size_t start = 0, end = 0; 
    int visual = (*mode == VISUAL);
    if (visual){
        start = buf->anchor < buf->cursor ? buf->anchor : buf->cursor;
        end = buf->anchor < buf->cursor ? buf->cursor : buf->anchor;
    }

    for (size_t i = 0; i <= buf->gb->text_size; i++){
        if (i == buf->cursor){
            cy = y - buf->top_row;
            cx = x;
            if (cx >= cols) cx = cols - 1;
        }
        if (i == buf->gb->text_size) break;

        while (t < tk->count && i >= tk->tokens[t].start + tk->tokens[t].length) t++;

        char c = get_char(buf->gb, i);

        if (c == '\n'){
            y++;
            x = OFFSET;
            if (y - buf->top_row >= rows - 2) break;
            continue;
        }

        if (y >= buf->top_row && x < cols){
            int pair = 1;
            if (t < tk->count && i >= tk->tokens[t].start)
                pair = get_token_color(tk->tokens[t].type);
            if (visual && i >= start && i <= end)
                pair = 7;            

            mvaddch(y - buf->top_row, x, (chtype)c | COLOR_PAIR(pair));
        }
        x++;
    }
    move(cy, cx);
}

void render_status_bar(Buffer* buf, Mode* mode){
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
    get_screen_position(buf, &cy, &cx);
    mvprintw(rows - 2, 16, "[ %d : %d ]", cx, cy);

    if (buf->edited) mvprintw(rows - 2, 26, "[+]");

    int len = strlen(buf->filename);
    mvprintw(rows - 2, cols - len - 1, "%s", buf->filename);
}

void render_line_numbers(Buffer* buf){
    int rows, cols;
    getmaxyx(stdscr, rows, cols);
    int max_rows = rows - 2;

    int count = 1;
    for (size_t i = 0; i < buf->gb->text_size; i++)
        if (get_char(buf->gb, i) == '\n') count++;

    int offset = digits(count) + 1;
    int cur_line = get_cursor_line(buf);

    for (int r = 0; r < max_rows; r++){
        int line = r + buf->top_row;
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

void render_command_line(Buffer* buf, Mode* mode){
    if (*mode != COMMAND) return;
    int rows, cols;
    getmaxyx(stdscr, rows, cols);
    mvaddch(rows - 1, 1, ':');
    if (buf->cmd) addch(buf->cmd);
}

void get_screen_position(Buffer* buf, int* y, int* x){
    *y = 0;
    *x = 0;

    for (size_t i = 0; i < buf->cursor; i++){
        char c = get_char(buf->gb, i);
        if (c == '\n'){
            (*y)++;
            *x = 0;
        } else {
            (*x)++;
        }
    }
}

void handle_insert(Buffer* buf, Mode* mode, int ch){
    if (ch == 27) *mode = NORMAL;
    else if (ch == '\t'){
        for (int i = 0; i < 4; i++){
            insert_char_buffer(buf, '\t');
        }
    } 
    else if (ch == KEY_BACKSPACE) backspace(buf);
    else if (ch == 127) delete_(buf);
    else if (ch == KEY_ENTER || ch == '\n'){
        if (get_char(buf->gb, buf->cursor + 1) == '\t'){
            insert_char_buffer(buf, '\n');
            for (int i = 0; i < 4; i++) insert_char_buffer(buf, '\t');
        } else insert_char_buffer(buf, '\n');
    } else if (ch == '\t') insert_char_buffer(buf, '\t');
    else if (ch == KEY_UP) move_up(buf);
    else if (ch == KEY_DOWN) move_down(buf);
    else if (ch == KEY_LEFT) move_left(buf);
    else if (ch == KEY_RIGHT) move_right(buf);
    else if (ch >= 32 && ch < 127) insert_char_buffer(buf, (char)ch);
}

void handle_normal(Buffer* buf, Mode* mode, int ch){
    if (isdigit(ch)){
        buf->multiplier = (buf->multiplier * 10) + (ch - '0');
        return;
    }
    
    if (buf->pending_key){
        int first = buf->pending_key;
        buf->pending_key = 0;

        if (first == 'c'){
            switch (ch){
                case 'l': delete_line(buf); break;
                case 'w': delete_word(buf); break;
                case 'c': delete_(buf);
            }
        }
        buf->multiplier = 0;
        return;
    }

    switch (ch){
        case 'i': *mode = INSERT; break;
        case 'a': *mode = INSERT; move_right(buf); break;
        case 'r': *mode = REPLACE; break;
        case 'v': *mode = VISUAL; buf->anchor = buf->cursor; break;
        case 'd': move_left(buf); break;
        case 'j': move_up(buf); break;
        case 'f': move_down(buf); break;
        case 'k': move_right(buf); break;
        case 'K': move_to_line_end(buf); break;
        case 'D': move_to_line_start(buf); break;
        case 'J': move_to_file_start(buf); break;
        case 'F': move_to_file_end(buf); break;
        case 'l': move_to_start_next_word(buf); break;
        case 'L': move_to_end_curr_word(buf); break;
        case 's': move_to_start_curr_word(buf); break;
        case 'S': move_to_end_prev_word(buf); break;
        case 'c': buf->pending_key = ch; return;
        case ':': { *mode = COMMAND; buf->cmd = 0; return; }
    }
    buf->multiplier = 0;
}

void handle_replace(Buffer* buf, Mode* mode, int ch){
    if (ch >= 32 && ch <= 126){
        replace(buf, (char)ch);
        *mode = NORMAL;
    } else *mode = NORMAL;
}

void handle_command(Buffer* buf, Mode* mode, int ch){
    if (ch == 'w' || ch == 'q') buf->cmd = ch;
    else if (ch == '\n' && buf->cmd == 'w'){
        save_to_file(buf->gb, buf->filename);
        buf->edited = false;
    } else if (ch == '\n' && buf->cmd == 'q') buf->quit = 1;
    if (ch == '\n' || ch == 27){
        *mode = NORMAL;
        buf->cmd = 0;
    }
}

void handle_visual(Buffer* buf, Mode* mode, int ch){
    if (ch == 27) { *mode = NORMAL; return; }
    if (isdigit(ch)){
        buf->multiplier = (buf->multiplier * 10) + (ch - '0');
        return;
    }
    switch(ch){
        case 'd': move_left(buf); break;
        case 'j': move_up(buf); break;
        case 'f': move_down(buf); break;
        case 'k': move_right(buf); break;
        case 'K': move_to_line_end(buf); break;
        case 'D': move_to_line_start(buf); break;
        case 'J': move_to_file_start(buf); break;
        case 'F': move_to_file_end(buf); break;
        case 'l': move_to_start_next_word(buf); break;
        case 'L': move_to_end_curr_word(buf); break;
        case 's': move_to_start_curr_word(buf); break;
        case 'S': move_to_end_prev_word(buf); break;
        case 'c': {
            size_t start = buf->anchor < buf->cursor ? buf->anchor : buf->cursor;
            size_t end = buf->anchor < buf->cursor ? buf->cursor : buf->anchor;
            delete_range(buf->gb, start, end + 1);
            buf->cursor = start;
            *mode = NORMAL;
            break;
            }
    }
    buf->multiplier = 0; 
    
}

void handle_key(Buffer* buf, Mode* mode, int ch){
    size_t multiplier = 0; 
    if (*mode == INSERT){
        handle_insert(buf, mode, ch);
    } else if (*mode == REPLACE){
        handle_replace(buf, mode, ch);
    } else if (*mode == COMMAND){
        handle_command(buf, mode, ch);
    } else if (*mode == VISUAL){
        handle_visual(buf, mode, ch);
    } else {
        handle_normal(buf, mode, ch);
    }

if (*mode == NORMAL){
    if (buf->cursor > 0 && (get_char(buf->gb, buf->cursor) == '\n' ||
                           get_char(buf->gb, buf->cursor) == EOF) && get_char(buf->gb, buf->cursor - 1) != '\n'){
        buf->cursor--;
    }
}
}

void set_cursor_shape(Mode mode){
    printf("\033[%d q", mode == INSERT ? 6 : mode == REPLACE ? 4 : 2);
    fflush(stdout);
}
