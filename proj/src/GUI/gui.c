#include "gui.h"

void setup_sprites(){

}

void draw(){
    VG_clear();
    load_map();
    draw_character(get_player());
    draw_cursor(get_cursor()->position);
    swap_buffers();
}

void draw_cursor(Position position){
    vg_draw_rectangle(position.x, position.y, 10, 10 ,0x00FFFF00);
}
void draw_character(Player *player){
    vg_draw_rectangle(player->position.x, player->position.y, player->width, player->height, PLAYER_COLOR);
}

