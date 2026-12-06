#ifndef TERMINAL_H
#define TERMINAL_H
#include "gapbuffer.h"
#include "editor.h"

typedef enum { NORMAL, INSERT, REPLACE, VISUAL, COMMAND } Mode;

void render_buffer(Editor* ed, Mode* mode);
void render_buffer_in_c(Editor* ed, Mode* mode);
void render_status_bar(Editor* ed, Mode* mode);
void render_line_numbers(Editor* ed);
void render_command_line(Editor* ed, Mode* mode);

void get_screen_position(Editor* ed, int* y, int* x);
void handle_insert(Editor* ed, Mode* mode, int ch);
void handle_normal(Editor* ed, Mode* mode, int ch);
void handle_replace(Editor* ed, Mode* mode, int ch);
void handle_command_line(Editor* ed, Mode* mode, int ch);
void handle_visual(Editor* ed, Mode* mode, int ch);
void handle_key(Editor* ed, Mode* mode, int ch);
void set_cursor_shape(Mode mode);
#endif // !TERMINAL_H
