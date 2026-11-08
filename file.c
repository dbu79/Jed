#include "stdlib.h"
#include "stdio.h"
#include "string.h"
#include "assert.h"

#include "gapbuffer.h"

int load_file(GapBuffer* gb, const char* filename){
    assert(gb->text_size == 0 && "You can only load files into an empty buffer.");

    FILE* file = fopen(filename, "r");
    if (file == NULL){
        perror("Error opening file.");
        return 0;
        } 
    
    int ch = 0;
    int i = 0;
    while ((ch = fgetc(file)) != EOF){
        insert_char(gb, ch, i);
        i++;
    }

    fclose(file);
    return 1;
}

int save_to_file(GapBuffer* gb, const char* filename){
    FILE* file = fopen(filename, "w");
    if (file == NULL){
        perror("Error opening file.");
        return 0;
    }

    for (size_t i = 0; i < gb->gap_start; i++){
        fputc(gb->buffer[i], file);
    }
    for (size_t i = gb->gap_end; i < gb->capacity; i++){
        fputc(gb->buffer[i], file);
    }

    fclose(file);
    return 1;
}
