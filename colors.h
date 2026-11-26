#ifndef COLORS
#define COLORS
#include <ncurses.h>

typedef enum {
    BG = 16,     
    FG,     
    WHITE,  
    GOLD,   
    GREY,   
    DIM,    
    LINE,   
    COMMENT,
} Color;

void init_colors(void);

#endif // !COLORS
