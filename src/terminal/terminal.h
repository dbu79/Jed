#ifndef TERMINAL_H
#define TERMINAL_H
#include "../gapbuffer.h"
#include "../buffer.h"
#include "../editor.h"
#include "../explorer.h"

typedef enum { NORMAL, INSERT, REPLACE, VISUAL, COMMAND, EXPLORER } Mode;

void get_screen_position(Buffer* buf, int* y, int* x);
void handle_insert(Buffer* buf, Mode* mode, int ch);
void handle_normal(Editor* ed, Buffer* buf, Mode* mode, int ch);
void handle_replace(Buffer* buf, Mode* mode, int ch);
void handle_command(Editor* ed, Buffer* buf, Mode* mode, int ch);
void execute_command(Editor* ed, const char* line);
void handle_visual(Buffer* buf, Mode* mode, int ch);
void handle_explorer(Buffer* buf, Mode* mode, int ch, Explorer* ex);
void handle_key(Editor* ed, Buffer* buf, Mode* mode, int ch, Explorer* ex);
void set_cursor_shape(Mode mode);

#endif // !TERMINAL_H
