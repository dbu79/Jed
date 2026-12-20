#include <ncurses.h>
#include <string.h>
#include "../colors.h"
#include "../explorer.h"
#include "terminal.h"

static int digits(int n){
    int d = 1;
    while (n >= 10){
        n /= 10;
        ++d;
    }
    return d;
}

static int offset(Buffer* buf){
    return digits(count_lines(buf->gb)) + 3;
}

static int offset_ex(Explorer* ex){
    return digits(ex->count) + 3;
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


void render_buffer(Buffer* buf, Mode* mode){
    bkgd(COLOR_PAIR(1));
    move(1, 0);
    int rows, cols;
    getmaxyx(stdscr, rows, cols);
    int off = offset(buf);
    int y = 1, x = off; // Draw position
    int cy = 1, cx = off; // Cursor position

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
            x = off;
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
    move(1, 0);
    int rows, cols;
    getmaxyx(stdscr, rows, cols);
    int off = offset(buf);
    int y = 1, x = off; // Draw position
    int cy = 1, cx = off; // Cursor position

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
            x = off;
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
    mvprintw(rows - 2, 16, "[ %d : %d ]", cx + 1, cy + 1);

    if (buf->edited) mvprintw(rows - 2, 26, "[+]");
}

void render_line_numbers(Buffer* buf){
    int rows = getmaxy(stdscr);
    int max_rows = rows - 2;

    int count = count_lines(buf->gb);
    int offset = digits(count) + 1;
    int cur_line = get_cursor_line(buf);

    for (int r = 0; r < max_rows; r++){
        int line = r + buf->top_row;
        if (line >= count) break;

        if (line == cur_line){
            attron(A_BOLD);
            mvprintw(r + 1, 0, "%*d ", offset, line + 1);
            attroff(A_BOLD);
        } else {
            attron(A_DIM);
            mvprintw(r + 1, 0, "%*d ", offset, abs(line - cur_line));
            attroff(A_DIM);
        }
    }
}

void render_explorer_line_numbers(Explorer *ex) {
    int rows = getmaxy(stdscr);
    int max_rows = rows - 2;

    int offset = digits(ex->count) + 1;
    int cur_line = (int)ex->current;

    for (int r = 0; r < max_rows; r++) {
        int line = r + ex->top_row;
        if (line >= (int)ex->count) break;

        if (line == cur_line) {
            attron(A_BOLD);
            mvprintw(r + 1, 0, "%*d ", offset, line + 1);
            attroff(A_BOLD);
        } else {
            attron(A_DIM);
            mvprintw(r + 1, 0, "%*d ", offset, abs(line - cur_line));
            attroff(A_DIM);
        }
    }
}

void render_command_line(Buffer* buf, Mode* mode){
    if (*mode != COMMAND) return;
    int rows = getmaxy(stdscr);
    mvaddch(rows - 1, 1, ':');
    if (buf->cmd_len > 0) addstr(buf->cmd);
}

void render_buffer_line(Editor* ed) {
    int cols = getmaxx(stdscr);

    move(0, 0);
    for (int i = 0; i < cols; i++) addch(' ');

    int x = 0;
    for (size_t i = 0; i < ed->count && x < cols; i++) {
        const char* fn = ed->bufs[i]->filename;
        const char* name = (fn && *fn) ? fn : "[No Name]";
        char label[128];
        int len = snprintf(label, sizeof label, " %s ", name);
        if (len >= (int)sizeof label) len = sizeof label - 1;

        bool is_cur = (i == (size_t)ed->current);
        if (is_cur){
            attron(A_BOLD); 
            attron(COLOR_PAIR(7));
        }
        mvaddnstr(0, x, label, cols - x);
        if (is_cur){
            attroff(A_BOLD); 
            attroff(COLOR_PAIR(7));
        }

        x += len + 1;
    }
}


void render_explorer(Explorer* ex){
    bkgd(COLOR_PAIR(1));
    int rows, cols;
    getmaxyx(stdscr, rows, cols);
    int off = offset_ex(ex);
    int height = rows - 3;
    if (height < 1) return;
    
    if (ex->current < (size_t)ex->top_row)
        ex->top_row = ex->current;
    else if (ex->current >= (size_t)ex->top_row + height)
        ex->top_row = ex->current - height + 1;

    for (int i = 0; i < height; i++) {
        size_t idx = ex->top_row + i;
        if (idx >= ex->count) break;

        const ExplorerEntry *e = &ex->entries[idx];
        int y = 1 + i;
        bool sel = (idx == ex->current);

        if (sel) attron(COLOR_PAIR(4));
        mvhline(y, off, ' ', cols - off);
        mvprintw(y, off, "%.*s%s", cols - off - 1, e->name, e->is_dir ? "/" : "");
        if (sel) attroff(COLOR_PAIR(4));
    }
}

void render(Editor *ed, Buffer *buf, Explorer *ex, Mode *mode) {
    render_buffer_line(ed);
    render_status_bar(buf, mode);

    if (*mode != EXPLORER) {
        const char *extension = buf->filename ? strrchr(buf->filename, '.') : NULL;
        render_line_numbers(buf);
        if (extension && (strcmp(extension, ".c") == 0 || strcmp(extension, ".h") == 0)) {
            lex(buf->gb, buf->tokens);
            render_buffer_in_c(buf, mode);
        } else {
            render_buffer(buf, mode);
        }
    } else {
        render_explorer_line_numbers(ex);
        render_explorer(ex);
    }
    render_command_line(buf, mode);
}
