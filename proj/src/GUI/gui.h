#ifndef _GUI_H_
#define _GUI_H_

#include <lcom/lcf.h>
#include "src/GUI/gui.h"
#include "src/Model/Position.h"
#include "src/Controller/Game/GameController.h"
#include "src/Controller/Game/PlayerController.h"
#include "src/Controller/Game/MapController.h"
#include "src/Model/Elements/player.h"
#include "src/GUI/map.h"
#include "src/GUI/sprites.h"
#include "src/Model/Elements/Sprite.h"
#include "src/GUI/bitmap.h"
#include "src/Controller/VBE/GPU.h"

void setup_sprites();
void draw();
void draw_cursor(Position position);
void draw_character(Position position);
void draw_Map();


#endif
