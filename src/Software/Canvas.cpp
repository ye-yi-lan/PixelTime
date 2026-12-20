#include"Software\Canvas.h"
#include"config.h"

CRGB Canvas::buf[CANVAS_WIDTH][CANVAS_HIGH] = {0};

Canvas::Canvas(){
    legal_area={0,CANVAS_WIDTH-1,0,CANVAS_HIGH-1};
    view_size={SCREEN_WIDTH,SCREEN_HIGH};
    view_pos={0,0};
    screen_pos={0,0};
}
