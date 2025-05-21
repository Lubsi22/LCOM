#include "gui.h"

static sprite_t *ribeira = NULL;

void setup_sprites(){
    ribeira = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/ribeira_24.bmp", 0x115);

    if (ribeira == NULL){
        printf("Error loading ribeira background\n");
    }
}

void draw(){
    VG_clear();
    draw_bitmaps();
    draw_cursor(get_cursor()->position);
    swap_buffers();
}

void draw_cursor(Position position){
    vg_draw_rectangle(position.x, position.y, 10, 10 ,0x00FFFF00);
}
void draw_character(Player *player){
    vg_draw_rectangle(player->position.x, player->position.y, player->width, player->height, PLAYER_COLOR);
}
void draw_bitmaps(){
    vg_draw_sprite(ribeira);
}

