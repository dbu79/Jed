#ifndef FILE_H
#define FILE_H

#include "gapbuffer.h"
#include "buffer.h"

int load_file(GapBuffer* gb, const char* filename);
int save_to_file(GapBuffer* gb, const char* filename);

Buffer* open_buffer(const char* filename);
#endif // FILE_H
