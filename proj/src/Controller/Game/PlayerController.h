#ifndef _PLAYERCONTROLLER_H_
#define _PLAYERCONTROLLER_H_

#include "src/include.h"
#include "src/Controller/Game/GameController.h"
#include "src/Model/Elements/player.h"


#define PLAYER_COLOR 0x0000FF // Blue
#define GRAVITY 1
#define JUMP_VELOCITY -12
#define MOVE_SPEED 4

static bool left_pressed = false;
static bool right_pressed = false;

void update_player();
void handle_player_input(uint8_t scan_code[2]);

#endif
