#ifndef _GUI_H_
#define _GUI_H_

#include <lcom/lcf.h>
#include "src/GUI/gui.h"
#include "src/Model/Position.h"
#include "src/Controller/Game/GameController.h"

void setup_sprites();
void draw();
void draw_cursor(Position position);
void draw_character(Position position);


#endif
