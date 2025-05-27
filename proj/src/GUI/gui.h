#ifndef _GUI_H_
#define _GUI_H_

#include "src/Controller/Game/GameController.h"
#include "src/Controller/Game/PlayerController.h"
#include "src/GUI/bitmap.h"
#include "src/GUI/gui.h"
#include "src/GUI/map.h"
#include "src/GUI/sprites.h"
#include "src/Model/Elements/Sprite.h"
#include "src/Model/Elements/player.h"
#include "src/Model/Position.h"
#include <lcom/lcf.h>

void setup_sprites();
void draw();
void draw_buttons();
void draw_playButton(Position position);
void draw_optionsButton(Position position);
void draw_exitButton(Position position);
void draw_cursor(Position position);
void draw_character(Player *player);
void draw_bitmaps();

#endif
