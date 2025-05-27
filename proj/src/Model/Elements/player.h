#ifndef _PLAYER_H_
#define _PLAYER_H_

#include <stdint.h>
#include <stdbool.h>

#include "src/include.h"
#include "src/Model/Position.h"
#include "src/Model/Elements/Backpack.h"

typedef struct {
    Position position;
    int16_t width, height;
    int16_t vy;
    bool on_ground;
    Backpack *backpack;
} Player;

Player *new_Player(Position position, bool on_ground);
void delete_Player(Player *p);

Position get_Player_Position(Player *p);

#endif
