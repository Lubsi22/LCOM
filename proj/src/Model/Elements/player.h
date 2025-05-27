#ifndef _PLAYER_H_
#define _PLAYER_H_

#include <stdint.h>
#include <stdbool.h>

#include "src/include.h"
#include "src/Model/Position.h"

typedef struct {
    Position position;
    int16_t width, height;
    int16_t vy;
    bool on_ground;
} Player;

Player *new_Player(Position position, int16_t width, int16_t height, bool on_ground, int16_t vy);
void delete_Player(Player *p);

Position get_Player_Position(Player *p);

#endif
