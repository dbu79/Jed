#include "stdlib.h"
#include "stdio.h"
#include "string.h"
#include "assert.h"

#include "file.h"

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
        if(!insert_char(gb, ch, i)){
            perror("Error loading file.");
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
    if (file == NULL){
        perror("Error opening file.");
        return 0;
    }
    size_t tail = gb->capacity - gb->gap_end;
    if (fwrite(gb->buffer, sizeof(char), gb->gap_start, file) != gb->gap_start || 
        fwrite(gb->buffer + gb->gap_end, sizeof(char), tail, file) != tail){
        fclose(file);
        return 0;
    }

    fclose(file);
    return 1;
}
