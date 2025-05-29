#ifndef _GUI_H_
#define _GUI_H_

#include "src/Controller/Game/GameController.h"
#include "src/Controller/Game/PlayerController.h"
#include "src/Controller/Game/MapController.h"
#include "src/Model/Elements/player.h"
#include "src/Model/Elements/Sprite.h"
#include "src/GUI/bitmap.h"
#include "src/Controller/VBE/GPU.h"
#include "src/Model/Elements/Bgs.h"

extern sprite_t *playButton;
extern sprite_t *optionsButton;
extern sprite_t *exitButton;
extern Position playButtonPosition;
extern Position optionsButtonPosition;
extern Position exitButtonPosition;


extern BG bg;

void setup_sprites();
void draw();
void draw_buttons();
void draw_playButton(Position position);
void draw_optionsButton(Position position);
void draw_exitButton(Position position);
void draw_cursor(Position position);
void draw_character(Position position);
bool is_button_clicked(sprite_t *button, Position buttonPos);
void draw_hotbar(Backpack *b);
void draw_bitmaps();
void draw_Map();


#endif
