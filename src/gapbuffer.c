#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include "assert.h"

#include "gapbuffer.h"

// typedef struct {
//     char* buffer;
//     size_t gap_start;
//     size_t gap_end;
//     size_t text_size;
//     size_t capacity;
// } GapBuffer;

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

void free_gapbuffer(GapBuffer* gb){
    if (!gb){
        return;
    }
    free(gb->buffer);
    free(gb);
}

int expand(GapBuffer* gb){
    size_t growth = gb->capacity; // Doubling
    
    char* temp = realloc(gb->buffer, (gb->capacity + growth) * sizeof(char));
    if (!temp) return 0;
    gb->buffer = temp;

    size_t n = gb->capacity - gb->gap_end; // Text after gap  
    memmove(gb->buffer + gb->gap_end + growth, gb->buffer + gb->gap_end , n);
    gb->gap_end += growth;
    gb->capacity += growth;
    return 1;
} 

void move_gap_to(GapBuffer* gb, size_t location){
    if (location > gb->text_size) return;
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

int insert_char(GapBuffer* gb, char c, size_t location){
    if (location > gb->text_size) return 0;
    if (gb->gap_start == gb->gap_end){
        if(!expand(gb)) return 0;
    }

    move_gap_to(gb, location);
    gb->buffer[gb->gap_start] = c;
    gb->gap_start++;
    gb->text_size++;

    return 1;
}

int replace_char(GapBuffer* gb, char c, size_t location){
    if (location >= gb->text_size) return 0;
    
    if (location < gb->gap_start){
        gb->buffer[location] = c;
    } else {
        size_t text_index = location + (gb->gap_end - gb->gap_start);
        gb->buffer[text_index] = c;
    }
    return 1;
}

int delete_char(GapBuffer* gb, size_t location){
    if (location >= gb->text_size) return 0;

     move_gap_to(gb, location + 1);
     gb->gap_start--;
     gb->text_size--;
     return 1;
}

int delete_range(GapBuffer* gb, size_t start, size_t end){
    if (end > gb->text_size) end = gb->text_size;
    if (end <= start) return 0;

    move_gap_to(gb, start);
    gb->gap_end += (end - start);
    gb->text_size = gb->text_size - (end - start);
    return 1;
}

char get_char(GapBuffer* gb, size_t location){
    if (location >= gb->text_size) return EOF;
    if (location < gb->gap_start){
        return gb->buffer[location];
    } else {
        return gb->buffer[location + (gb->gap_end - gb->gap_start)];
    }
}


// int main(){
//     GapBuffer* gb = create_buffer(12);
//     insert_char(gb, 'A', 0);
//     insert_char(gb, 'B', 0);
//     insert_char(gb, 'A', 1);
//     for (size_t i = 0; i < gb->capacity; i++){
//         if (i >= gb->gap_start && i < gb->gap_end){
//             printf("%c", '_');
//         } else {
//             printf("%c", gb->buffer[i]);
//         }
//     }
//     printf("\n");
//     printf("%zu", gb->gap_start);
//     return 0;
// }

