#include "gui.h"

static sprite_t *cursor1 = NULL;
static sprite_t *characterFront = NULL;
static sprite_t *W_Dirt = NULL;
static sprite_t *Dirt = NULL;

void setup_sprites(){
    cursor1 = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/cursor/Cursor_32.bmp", 0x14C);
    characterFront = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Character/Character_32.bmp", 0x14C);
    W_Dirt = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Map/Dirt/w-grass_32.bmp", 0x14C);
    Dirt = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Map/Dirt/dirt_32.bmp", 0x14C);
}

void draw(){
    VG_clear();
    draw_character(get_player()->position);
    draw_cursor(get_cursor()->position);
    swap_buffers();
}

void draw_cursor(Position position){
    cursor1->position = position;
    vg_draw_sprite(cursor1);
}
void draw_character(Position position){
    characterFront->position = position;
    vg_draw_sprite(characterFront);
}

void draw_Map(){
    
}

