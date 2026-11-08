#include "stdio.h"
#include "stdlib.h"
#include "ctype.h"
#include "string.h"

typedef struct {
    char* buffer; 
    size_t gap_start;
    size_t gap_end;
    size_t text_size; // Text size
    size_t capacity;    // Total allocated capacity
} GapBuffer;

GapBuffer* create_buffer(size_t initial_capacity){
    if (initial_capacity == 0) initial_capacity = 12;
    
    GapBuffer* gb = malloc(sizeof(GapBuffer));
    if (!gb) return NULL;
    
    gb->capacity = initial_capacity;
    gb->buffer = malloc(gb->capacity * sizeof(char));
    if (!gb->buffer){
        free(gb);
        return NULL;
    }
    gb->gap_start = 0;
    gb->gap_end = initial_capacity;
    gb->text_size = 0;
    return gb;
}

void free_buffer(GapBuffer* gb){
    if (!gb){
        return;
    }
    free(gb->buffer);
    free(gb);
}

void expand(GapBuffer* gb){
    size_t new_size = gb->text_size + 12;

    char* temp = realloc(gb->buffer, new_size * sizeof(char));

    if (temp == NULL){
        return;
    }

    gb->buffer = temp;
    gb->gap_end += 12;
    gb->capacity = new_size;
} 

void move_gap_forward(GapBuffer* gb){
    // Move gap forward by 1
    if (gb->text_size != gb->gap_end){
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

void move_gap_to(GapBuffer* gb, size_t location){
    if (location < gb->gap_start){
        size_t n = gb->gap_start - location;
        memmove(gb->buffer + gb->gap_end - n, gb->buffer + location, n);
        gb->gap_start -= n;
        gb->gap_end -= n;
    } else if (location > gb->gap_start){
        size_t n = location - gb->gap_start;
        memmove(gb->buffer + gb->gap_start, gb->buffer + gb->gap_end, n);
        gb->gap_start += n;
        gb->gap_end += n;
    }
}

void insert_char(GapBuffer* gb, char c, size_t location){
    if (location < gb->text_size) return;
    if (gb->gap_start == gb->gap_end){
        expand(gb);
    }

    move_gap_to(gb, location);
    gb->buffer[gb->gap_start] = c;
    gb->gap_start++;
}

void insert_char(GapBuffer* gb, char c, size_t location){
    if (gb->gap_start == gb->gap_end){
        expand(gb);
    }
    if (location == gb->gap_start){
        gb->buffer[gb->gap_start] = c;
        gb->gap_start++;
    } else if (location > gb->gap_start){
        size_t difference = location - gb->gap_start;
        for (size_t i = 0; i<difference; i++){
            move_gap_forward(gb);
        }
        gb->buffer[gb->gap_start] = c;
        gb->gap_start++;
    } else {
        // location < gap_start
        size_t difference = gb->gap_start - location;
        for (size_t i = 0; i < difference; i++){
            move_gap_backward(gb);
        }
        gb->buffer[gb->gap_start] = c;
        gb->gap_start++;
    }
    gb->text_size++;
}

void replace_char(GapBuffer* gb, char c, size_t location){
    if (location < gb->gap_start){
        size_t difference = gb->gap_start - location - 1;
        for (size_t i = 0; i < difference; i++){
            move_gap_backward(gb);
        }
        gb->buffer[gb->gap_start - 1] = c;
    } else {
        size_t difference = location - gb->gap_start + 1;
        for (size_t i = 0; i < difference; i++){
            move_gap_forward(gb);
        }
        gb->buffer[gb->gap_start - 1] = c;
    }
}

int main(){
    GapBuffer* gb = create_buffer(12);
    insert_char(gb, 'a', 0);
    printf("Gap start: %zu, Gap end: %zu\n", gb->gap_start, gb->gap_end);
    replace_char(gb, 'b', 0);
    replace_char(gb, 'c', 0);
    for (size_t i = 0; i < gb->capacity; i++){
        if (isalpha(gb->buffer[i])){
            printf("%c", gb->buffer[i]);
        } else {
            printf("%c", '_');
        }
    }
    printf("\n");
    printf("Gap start: %zu, Gap end: %zu\n", gb->gap_start, gb->gap_end);
    return 0;
}


