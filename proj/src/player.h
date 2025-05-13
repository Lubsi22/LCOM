#ifndef _PLAYER_H_
#define _PLAYER_H_

#include <stdint.h>
#include <stdbool.h>

typedef struct {
    int x, y;
    int width, height;
    int vx, vy; // velocity x and y
    bool on_ground;
} Player;

void init_player();
void update_player();
void draw_player();
void handle_player_input(uint8_t code1, uint8_t code2);

#endif
