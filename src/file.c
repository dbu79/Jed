#include "stdlib.h"
#include "stdio.h"
#include "string.h"
#include "assert.h"
#include <stdbool.h>
#include <errno.h>

#include "file.h"

int load_file(GapBuffer* gb, const char* filename){
    assert(gb->text_size == 0 && "You can only load files into an empty buffer.");

    FILE* file = fopen(filename, "r");
    if (file == NULL){
        return (errno == ENOENT) ? -1 : 0;
        } 
    
    int ch = 0;
    int i = 0;
    while ((ch = fgetc(file)) != EOF){
        if(!insert_char(gb, ch, i)){
            fclose(file);
            return 0;
        }
        i++;
    }

    fclose(file);
    return 1;
}

int save_to_file(GapBuffer* gb, const char* filename){
    FILE* file = fopen(filename, "w");
    if (!file) return 0; 

    size_t tail = gb->capacity - gb->gap_end;
    if (fwrite(gb->buffer, sizeof(char), gb->gap_start, file) != gb->gap_start || 
        fwrite(gb->buffer + gb->gap_end, sizeof(char), tail, file) != tail){
        fclose(file);
        return 0;
    }

    fclose(file);
    return 1;
}

Buffer* open_buffer(const char* filename){
    if (strcmp(filename, "") == 0) return NULL;
    GapBuffer* gb = create_buffer(128);
    if (load_file(gb, filename) == 0){ 
        free_gapbuffer(gb);
        return NULL;
    } 

    Buffer* buf =  calloc(1, sizeof(Buffer));
    buf->gb = gb;
    buf->filename = strdup(filename);
    buf->tokens = calloc(1, sizeof(TokenArray));

    return buf;
}
