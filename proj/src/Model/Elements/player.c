#include "player.h"

Player *new_Player(Position position, bool on_ground){

    Player *p = malloc(sizeof(*p));

    if( p == NULL){
        return NULL;
    }
    p->position = position;
    p->width = 1;
    p->height = 1;
    p->on_ground = on_ground;
    p->vy = 0;
    p->backpack = new_Backpack(9);
    p->state = PLAYER_IDLE;
    return p;
}

void delete_Player(Player *p){
    delete_Backpack(p->backpack);
    free(p);
}

Position get_Player_Position(Player *p){
    return p->position;
}
