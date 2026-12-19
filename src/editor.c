#include <stdbool.h>
#include <string.h>
#include "editor.h"

void add_buffer(Editor* ed, Buffer* buf){
    if (ed->count == ed->capacity){
        size_t new_cap = ed->capacity ? ed->capacity * 2 : 4;
        Buffer** temp = realloc(ed->bufs, new_cap * sizeof(Buffer*));
        if (!temp) return;
        ed->bufs = temp;
        ed->capacity = new_cap;
    }
    ed->bufs[ed->count++] = buf;
}

void remove_buffer(Editor* ed, size_t i){
    free_buffer(ed->bufs[i]);
    memmove(&ed->bufs[i], &ed->bufs[i + 1], (ed->count - i - 1) * sizeof(Buffer*));
    ed->count--;
    if (ed->count == 0){ ed->quit = true; return; }
    if (ed->current >= ed->count) ed->current = ed->count - 1;
}

void free_editor(Editor* ed){
    for (size_t i = 0; i < ed->count; i++){
        free_buffer(ed->bufs[i]);
    }
    free(ed->bufs);
    free(ed);
}

void switch_buffer_right(Editor* ed){
    if (ed->current < ed->count - 1) ed->current++;
}

void switch_buffer_left(Editor* ed){
    if (ed->current > 0) ed->current--;
}
