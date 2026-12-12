#ifndef TERMINAL_H
#define TERMINAL_H
#include "../gapbuffer.h"
#include "../buffer.h"

typedef enum { NORMAL, INSERT, REPLACE, VISUAL, COMMAND } Mode;

void render_buffer(Buffer* buf, Mode* mode);
void render_buffer_in_c(Buffer* buf, Mode* mode);
void render_status_bar(Buffer* buf, Mode* mode);
void render_line_numbers(Buffer* buf);
void render_command_line(Buffer* buf, Mode* mode);
void render_buffer_line(Buffer* buf);

void get_screen_position(Buffer* buf, int* y, int* x);
void handle_insert(Buffer* buf, Mode* mode, int ch);
void handle_normal(Buffer* buf, Mode* mode, int ch);
void handle_replace(Buffer* buf, Mode* mode, int ch);
void handle_command_line(Buffer* buf, Mode* mode, int ch);
void handle_visual(Buffer* buf, Mode* mode, int ch);
void handle_key(Buffer* buf, Mode* mode, int ch);
void set_cursor_shape(Mode mode);

#endif // !TERMINAL_H
