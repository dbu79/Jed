#ifndef GAP_BUFFER_H
#define GAP_BUFFER_H

#include "stddef.h"

typedef struct {
    char* buffer;
    size_t gap_start;
    size_t gap_end;
    size_t text_size;
    size_t capacity;
} GapBuffer;

GapBuffer* create_buffer(size_t initial_capacity);
void free_gapbuffer(GapBuffer* gb);
int expand(GapBuffer* gb);
void move_gap_to(GapBuffer* gb, size_t location);
int insert_char(GapBuffer* gb, char c, size_t location);
int replace_char(GapBuffer* gb, char c, size_t location);
int delete_char(GapBuffer* gb, size_t location);
int delete_range(GapBuffer* gb, size_t start, size_t end);
char get_char(GapBuffer* gb, size_t location);

#endif // GAP_BUFFER_H 
