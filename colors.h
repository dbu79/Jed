#ifndef COLORS
#define COLORS
#include <ncurses.h>

enum Color {
    BG, 
    FG, 
    DIM, 
    LINE, 
    MUTED,
    COMMENT,

    WHITE,
    CONST, 
    HIGHLIGHT,
    INFO,
    SUCCESS,
    WARNING,
    DANGER,

    GREEN, 
    ORANGE,
    RED,
    PINK,
    CYAN,
};

void init_colors(void);

#endif // !COLORS
