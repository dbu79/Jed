#ifndef EDITOR_H
#define EDITOR_H
#include "buffer.h"

typedef struct {
    Buffer** bufs;
    size_t count; 
    size_t size;
    size_t current; 
} Editor;

void add_buffer(Editor* ed, Buffer* buf);
void free_editor(Editor* ed);

#endif // !EDITOR_H
