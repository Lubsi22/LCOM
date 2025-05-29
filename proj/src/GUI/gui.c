#include "gui.h"

static sprite_t *cursor1 = NULL;
static sprite_t *characterFront = NULL;
static sprite_t *W_Dirt = NULL;
static sprite_t *Dirt = NULL;
static sprite_t *Sun_Sprite = NULL;
static sprite_t *Moon_Sprite = NULL;
static sprite_t *Cloud_Sprite = NULL;
static sprite_t *Cloud2_Sprite = NULL;
static sprite_t *BgDay = NULL;
static sprite_t *BgNight = NULL;
static sprite_t *BgSet = NULL;
static sprite_t *BgRise = NULL;


void setup_sprites(){
    cursor1 = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/cursor/Cursor_32.bmp", 0x14C);
    get_cursor()->width = cursor1->width; get_cursor()->height = cursor1->height;
    characterFront = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Character/Character_32.bmp", 0x14C);
    get_player()->height = characterFront->height; get_player()->width =characterFront->width;

    W_Dirt = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Map/Dirt/w-grass_32.bmp", 0x14C);
    Dirt = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Map/Dirt/dirt_32.bmp", 0x14C);
    Sun_Sprite = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Map/sun/sun_32.bmp", 0x14C);
    Moon_Sprite = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Map/moon/moon_32.bmp", 0x14C);
    Cloud_Sprite = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Map/cloud/cloud_32.bmp", 0x14C);
    Cloud2_Sprite = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Map/cloud/cloud2_32.bmp", 0x14C);
    BgDay = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Map/background/bgday/bg-day_32.bmp", 0x14C);
    BgNight = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Map/background/bgnight/bg-night_32.bmp", 0x14C);
    BgSet = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Map/background/bgset/bg-set_32.bmp", 0x14C);
    BgRise = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Map/background/bgrise/bg-sunrise_32.bmp", 0x14C);



}

void draw(){
    VG_clear();
    draw_Map();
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
    MapController *mc = get_MapController();

    switch(bg){
        case BG_DAY:
            vg_draw_sprite(BgDay);
            break;
        case BG_NIGHT:
            vg_draw_sprite(BgNight);
            break;
        case BG_SET:
            vg_draw_sprite(BgSet);
            break;
        case BG_RISE:
            vg_draw_sprite(BgRise);
            break;
    }
    
    Sun_Sprite->position = mc->map->sun.position;
    vg_draw_sprite_clipped(Sun_Sprite);
    Moon_Sprite->position = mc->map->moon.position;
    vg_draw_sprite_clipped(Moon_Sprite);
    Cloud_Sprite->position = mc->map->cloud.position;
    vg_draw_sprite_clipped(Cloud_Sprite);
    
    Cloud2_Sprite->position = mc->map->cloud2.position;
    vg_draw_sprite_clipped(Cloud2_Sprite);
    
    for(size_t i = 0; i < mc->map->count_earth; i++){
        if(mc->map->earth[i]->block_up){
            Dirt->position = mc->map->earth[i]->position;
            vg_draw_sprite(Dirt);
        }else{
            W_Dirt->position = mc->map->earth[i]->position;
            vg_draw_sprite(W_Dirt);
        }
    }

}
