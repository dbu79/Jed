#include "stdio.h"
#include "stdlib.h"

typedef struct {
    char* buffer; 
    size_t gap_start;
    size_t gap_end;
    size_t buffer_size;
} GapBuffer;

GapBuffer* create_gap_buffer(size_t initial_capacity){
    if (initial_capacity == 0) initial_capacity = 12;

    GapBuffer* gb = malloc(sizeof(GapBuffer));
    if (!gb) return NULL;

    gb->buffer = malloc(initial_capacity);
    if (!gb->buffer){
        free(gb);
        return NULL;
    }
    gb->gap_start = 0;
    gb->gap_end = initial_capacity;
    gb->buffer_size = initial_capacity;
    return gb;
}

void free_gap_buffer(GapBuffer* gb){
    if (!gb){
        return;
    }
    free(gb->buffer);
    free(gb);
}

void move_gap_forward(GapBuffer* gb){
    // Move gap forward by 1
    if (gb->buffer_size != gb->gap_end){
        // gap is not at end of buffer: 1 _ _ _ 2 3
        gb->buffer[gb->gap_start] = gb->buffer[gb->gap_end];
        gb->buffer[gb->gap_end] = gb->buffer[gb->gap_end+1];
        gb->gap_start++;
        gb->gap_end++;
    }
}

void move_gap_backward(GapBuffer* gb){
    if (gb->gap_start > 0){
        // 1 _ _ _ 2 3
        gb->buffer[gb->gap_end-1] = gb->buffer[gb->gap_start-1];
        gb->buffer[gb->gap_start - 1] = gb->buffer[gb->gap_start];
        gb->gap_start--;
        gb->gap_end--;
    }
}

void insert_char(GapBuffer* gb, char c, size_t location){
    if (location >= gb->gap_start){
        gb->buffer[gb->gap_start] = c;
        gb->gap_start++;
    } else if (location < gb->gap_start){
        size_t difference = gb->gap_start - location;
        for (size_t i = 0; i < difference; i++){
            move_gap_backward(gb);
        }
        gb->buffer[gb->gap_start] = c;
        gb->gap_start++;
    }
}

int main(){
    GapBuffer* gb = create_gap_buffer(12);
    return 0;
}


