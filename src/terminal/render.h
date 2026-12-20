#ifndef RENDER_H
#define RENDER_H

#include "../buffer.h"
#include "../explorer.h"
#include "terminal.h"

void get_screen_position(Buffer* buf, int* y, int* x);
void render_buffer(Buffer* buf, Mode* mode);
void render_buffer_in_c(Buffer* buf, Mode* mode);
void render_status_bar(Buffer* buf, Mode* mode);
void render_line_numbers(Buffer* buf);
void render_explorer_line_numbers(Explorer* ex);
void render_command_line(Buffer* buf, Mode* mode);
void render_buffer_line(Buffer* buf);
void render_explorer(Explorer* ex);

void render(Editor* ed, Buffer*, Explorer* ex, Mode* mode);
#endif // !RENDER_H
