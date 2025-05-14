#include "player.h"

Player *new_Player(Position position, bool on_ground, int16_t width, int16_t height, int16_t vx, int16_t vy){

    Player *p = malloc(sizeof(*p));

    if( p == NULL){
        return NULL;
    }
    p->position = position;
    p->on_ground = on_ground;
    p->width = width;
    p->height = height;
    p->vx = vx;
    p->vy = vy;
    return p;
}

void delete_Player(Player *p){
    free(p);
}

Position get_Player_Position(Player *p){
    return p->position;
}
