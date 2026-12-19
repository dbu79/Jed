#ifndef EDITOR_H
#define EDITOR_H
#include "buffer.h"

typedef struct {
    Buffer** bufs;
    size_t count; 
    size_t capacity;
    size_t current; 
    bool quit; 
} Editor;

void add_buffer(Editor* ed, Buffer* buf);
void remove_buffer(Editor* ed, size_t location);
void free_editor(Editor* ed);

// Buffer Motions
void switch_buffer_right(Editor* ed); void switch_buffer_left(Editor* ed);
void close_buffer(Editor* ed);
#endif // !EDITOR_H
