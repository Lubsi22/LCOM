#include "gui.h"

static sprite_t *menuBackground = NULL;
static sprite_t *playButton = NULL;
static sprite_t *optionsButton = NULL;
static sprite_t *exitButton = NULL;

void setup_sprites() {
  menuBackground = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/menu_background/menu_background_32.bmp", 0x14C);
  playButton = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/buttons/play_32.bmp", 0x14C);
  optionsButton = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/buttons/options_32.bmp", 0x14C);
  exitButton = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/buttons/exit_32.bmp", 0x14C);
  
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
  draw_bitmaps();
  draw_buttons();
  draw_cursor(get_cursor()->position);
  swap_buffers();
}

void draw_cursor(Position position) {
  vg_draw_rectangle(position.x, position.y, 10, 10, 0x00FFFF00);
}

void draw_character(Player *player) {
  vg_draw_rectangle(player->position.x, player->position.y, player->width, player->height, PLAYER_COLOR);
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
