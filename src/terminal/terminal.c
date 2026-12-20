#include <ncurses.h>
#include <stdio.h>
#include "terminal.h"
#include "../buffer.h"
#include "../file.h"
#include "../editor.h"
#include <string.h>
#include <ctype.h>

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

void handle_normal(Editor* ed, Buffer* buf, Mode* mode, int ch){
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
        case 'G': switch_buffer_left(ed); break;
        case 'H': switch_buffer_right(ed); break;
        case 'c': buf->pending_key = ch; return;
        case ':': { *mode = COMMAND; buf->cmd[1] = 0; return; }
        case 'e': *mode = EXPLORER; break;
    }
    buf->multiplier = 0;
}

void handle_replace(Buffer* buf, Mode* mode, int ch){
    if (ch >= 32 && ch <= 126){
        replace(buf, (char)ch);
        *mode = NORMAL;
    } else *mode = NORMAL;
}

void handle_command(Editor* ed, Explorer* ex, Buffer* buf, Mode* mode, int ch){
    if (ch == '\n' || ch == KEY_ENTER){
        char line[sizeof(buf->cmd)];
        strcpy(line, buf->cmd);
        buf->cmd_len = 0;
        *mode = NORMAL;
        execute_command(ed, ex, line, mode);
        return;
    }

    if (ch == KEY_BACKSPACE || ch == 127 || ch == 8){
        if (buf->cmd_len > 0){
            buf->cmd_len--;
            buf->cmd[buf->cmd_len] = '\0';
        }
    }

    else if (buf->cmd_len < sizeof(buf->cmd) - 1 && ch >= 32 && ch < 127){
        buf->cmd[buf->cmd_len++] = ch;
        buf->cmd[buf->cmd_len] = '\0';
    }

    if (ch == 27){
        buf->cmd_len = 0; 
        *mode = NORMAL;
        return;
    }
}

void execute_command(Editor* ed, Explorer* ex, const char* line, Mode* mode){
    if (strcmp(line, "w") == 0){
        Buffer* cur = ed->bufs[ed->current];
        if (cur->filename){
            save_to_file(cur->gb, cur->filename);
            cur->edited = false; 
        }
    } else if (strcmp(line, "q") == 0){
        remove_buffer(ed, ed->current);
    } else if (strncmp(line, "e ", 2) == 0){
        const char* path = line + 2;
        while (*path == ' ') path++;
        Buffer* nb = open_buffer(path);
        if (nb){
            add_buffer(ed, nb);
            ed->current = ed->count - 1;
        }
    } else if (strncmp(line, "exp ", 4) == 0){
        const char* path = line + 4;
        while (*path == ' ') path++;
        char* new_path = strdup(path);
        if (new_path){
            free(ex->path);
            ex->path = new_path;
            load_directories(ex, ex->path);
            *mode = EXPLORER;
        }
    } else {
        *mode = EXPLORER;      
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

void handle_explorer(Editor* ed, Explorer* ex, Mode* mode, int ch){
    if (ch == 27){ 
        load_directories(ex, ".");
        *mode = NORMAL; 
        return; 
    }
    switch(ch){
        case 'd': move_left_ex(ex); break;
        case 'j': move_up_ex(ex); break;
        case 'f': move_down_ex(ex); break;
        case 'k': move_right_ex(ex); break;
        case '\r':
        case '\n': {
            // Opens in new buffer
            if (!ex->entries[ex->current].is_dir){
                Buffer* nb = open_buffer(ex->entries[ex->current].name);
                add_buffer(ed, nb);
                ed->current++;
                *mode = NORMAL;
            }
            } break;
    }
}

void handle_key(Editor* ed, Buffer* buf, Mode* mode, int ch, Explorer* ex){
    if (ed->quit) return;
    buf = ed->bufs[ed->current];
    if (*mode == INSERT){
        handle_insert(buf, mode, ch);
    } else if (*mode == REPLACE){
        handle_replace(buf, mode, ch);
    } else if (*mode == COMMAND){
        handle_command(ed, ex, buf, mode, ch);
    } else if (*mode == VISUAL){
        handle_visual(buf, mode, ch);
    } else if (*mode == EXPLORER){
        handle_explorer(ed, ex, mode, ch);
    } else {
        handle_normal(ed, buf, mode, ch);
    }

    if (ed->quit) return;
    buf = ed->bufs[ed->current];

    if (*mode == NORMAL){
        if (buf->cursor > 0 && (get_char(buf->gb, buf->cursor) == '\n' ||
                               get_char(buf->gb, buf->cursor) == EOF) && get_char(buf->gb, buf->cursor - 1) != '\n'){
            buf->cursor--;
        }
    }
}

void set_cursor_shape(Mode mode){
    if (mode == EXPLORER) {
        printf("\033[?25l");
    } else {
        int shape = (mode == INSERT) ? 6 : (mode == REPLACE) ? 4 : 2;
        printf("\033[?25h\033[%d q", shape);
    }
    fflush(stdout);
}
