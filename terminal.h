#ifndef TERMINAL_H
#define TERMINAL_H
#include "gapbuffer.h"
#include "editor.h"

typedef enum { NORMAL, INSERT } Mode;

void render_buffer(Editor* ed);
void get_screen_position(GapBuffer* gb, size_t cursor, int* y, int* x);
void handle_key(Editor* ed, Mode mode, int ch);
#endif // !TERMINAL_H
