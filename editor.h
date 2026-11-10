#ifndef EDITOR_H
#define EDITOR_H

#include "stdlib.h"
#include "gapbuffer.c"

typedef struct {
    size_t col;
    size_t row;
} Cursor;

void move_left();
void move_right();
void move_up();
void move_down();

#endif // !EDITOR

