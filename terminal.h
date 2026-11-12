#ifndef TERMINAL_H
#define TERMINAL_H
#include "gapbuffer.h"
#include "editor.h"

typedef enum { NORMAL, INSERT } Mode;

void render_buffer(GapBuffer* gb);
void handle_key(Editor* ed, Mode mode, int ch);
#endif // !TERMINAL_H
