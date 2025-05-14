#include "gui.h"

void setup_sprites(){

}

void draw(){
    VG_clear();
    draw_cursor(get_cursor()->position);
}

void draw_cursor(Position position){
    vg_draw_rectangle(position.x, position.y, 10, 10 ,0x00FFFF00);
}
void draw_character(Position position){

}

