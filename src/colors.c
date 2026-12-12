#include "colors.h"
#include <ncurses.h>

void init_colors(void){
    start_color();

    if (!can_change_color()) return;
    
    init_color(BG, 0, 0, 0);
    init_color(FG, 690, 690, 690);
    init_color(WHITE, 1000, 1000, 1000);
    init_color(GOLD, 851, 729, 451);
    init_color(GREY, 467, 467, 467); 
    init_color(DIM, 300, 300, 300);
    init_color(HIGHLIGHT, 153, 153, 153);
    init_color(COMMENT, 314, 345, 365);

    init_pair(1, FG, BG);  
    init_pair(2, GOLD, BG);
    init_pair(3, GREY, BG);
    init_pair(4, WHITE, BG);
    init_pair(5, COMMENT, BG);
    init_pair(6, DIM, BG);    
    init_pair(7, FG, HIGHLIGHT); 
    init_pair(8, WHITE, WHITE);

    bkgd(COLOR_PAIR(1));
}
