#include "gui.h"

static sprite_t *cursor1 = NULL;
static sprite_t *characterIdle = NULL;
static sprite_t *characterJump = NULL;
static sprite_t *characterWalk[3] = {NULL}; // 3 images
static sprite_t *W_Dirt = NULL;
static sprite_t *Dirt = NULL;
static sprite_t *TreeFinalStage = NULL;

static int walk_frame = 0;
static int frame_counter = 0;
static bool facing_left = false;

void setup_sprites(){
    cursor1 = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/cursor/Cursor_32.bmp", 0x14C);
    get_cursor()->width = cursor1->width; get_cursor()->height = cursor1->height;

    characterIdle = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Character/Terraria_Idle_32_resized.bmp", 0x14C);
    characterJump = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Character/Terraria_Jump_32_resized.bmp", 0x14C);
    characterWalk[0] = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Character/Terraria_Walk0_32_resized.bmp", 0x14C);
    characterWalk[1] = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Character/Terraria_Walk1_32_resized.bmp", 0x14C);
    characterWalk[2] = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Character/Terraria_Walk2_32_resized.bmp", 0x14C);

    get_player()->height = characterIdle->height; get_player()->width =characterIdle->width;

    W_Dirt = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Map/Dirt/w-grass_32.bmp", 0x14C);
    Dirt = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Map/Dirt/dirt_32.bmp", 0x14C);

    TreeFinalStage = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Map/Tree/Tree_32.bmp", 0x14C);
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

void draw_character(Position position) {
    sprite_t *sprite = characterIdle;
    Player *pl = get_player();

    // Determine sprite state
    switch (pl->state) {
        case PLAYER_JUMPING:
            sprite = characterJump;
            break;
        case PLAYER_WALKING:
            sprite = characterWalk[walk_frame];
            break;
        case PLAYER_IDLE:
        default:
            sprite = characterIdle;
            break;
    }
    // Update walk frame if walking on ground
    if (pl->on_ground && (left_pressed || right_pressed)) {
        frame_counter++;
        if (frame_counter >= 10) { // modify value to adjust speed
            walk_frame = (walk_frame + 1) % 3;
            frame_counter = 0;
        }
    } else {
        walk_frame = 0;
        frame_counter = 0;
    }

    // Direction (update facing)
    if (left_pressed && !right_pressed) {
        facing_left = true;
    }
    else if (right_pressed && !left_pressed) {
        facing_left = false;
    }

    // Set position
    sprite->position = position;

    // Draw (flipped or normal)
    if (facing_left) {
        vg_draw_sprite(sprite);
    } else {
        vg_draw_sprite_flipped(sprite);
    }
}


void draw_Map(){
    MapController *mc = get_MapController();
    for(size_t i = 0; i < mc->map->count_trees; i++){
        if(mc->map->trees[i]->block_up){
            TreeFinalStage->position = mc->map->trees[i]->position;
            vg_draw_sprite(TreeFinalStage);
        }else{
            TreeFinalStage->position = mc->map->trees[i]->position;
            vg_draw_sprite(TreeFinalStage);
        }
    }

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

