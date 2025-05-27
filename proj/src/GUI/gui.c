#include "gui.h"

static sprite_t *cursor1 = NULL;
static sprite_t *characterFront = NULL;
static sprite_t *W_Dirt = NULL;
static sprite_t *Dirt = NULL;
static sprite_t *menuBackground = NULL;
static sprite_t *playButton = NULL;
static sprite_t *optionsButton = NULL;
static sprite_t *exitButton = NULL;


void setup_sprites() {
  menuBackground = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/menu_background/menu_background_32.bmp", 0x14C);
  playButton = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/buttons/play_32.bmp", 0x14C);
  optionsButton = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/buttons/options_32.bmp", 0x14C);
  exitButton = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/buttons/exit_32.bmp", 0x14C);

  cursor1 = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/cursor/Cursor_32.bmp", 0x14C);
  get_cursor()->width = cursor1->width; get_cursor()->height = cursor1->height;
  characterFront = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Character/Character_32.bmp", 0x14C);
  get_player()->height = characterFront->height; get_player()->width =characterFront->width;

  W_Dirt = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Map/Dirt/w-grass_32.bmp", 0x14C);
  Dirt = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Map/Dirt/dirt_32.bmp", 0x14C);
  
  if (menuBackground == NULL) {
    printf("Error loading menuBackground\n");
  }
  if (playButton == NULL) {
    printf("Error loading playButton\n");
  }
  if (optionsButton == NULL) {
    printf("Error loading playButton\n");
  }
  if (exitButton == NULL) {
    printf("Error loading playButton\n");
  }
}

void draw() {
  VG_clear();
  //draw_bitmaps(); esta a dar merda n sei porquê
  draw_buttons();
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

void draw_bitmaps() {
  menuBackground->position.x = 0;
  menuBackground->position.y = 0;
  vg_draw_sprite(menuBackground);
}

void draw_buttons() {
  Position playButtonPosition = {300, 250};
  Position optionsButtonPosition = {300, 330};
  Position exitButtonPosition = {300, 410};
  draw_playButton(playButtonPosition);
  draw_optionsButton(optionsButtonPosition);
  draw_exitButton(exitButtonPosition);
}

void draw_playButton(Position position) {
  playButton->position = position;
  vg_draw_sprite(playButton);
}

void draw_optionsButton(Position position) {
  optionsButton->position = position;
  vg_draw_sprite(optionsButton);
}

void draw_exitButton(Position position) {
  exitButton->position = position;
  vg_draw_sprite(exitButton);
}
