#ifndef FILE_H
#define FILE_H

#include "gapbuffer.h"

int load_file(GapBuffer* gb, const char* filename);
int save_to_file(GapBuffer* gb, const char* filename);

#endif // FILE_H
