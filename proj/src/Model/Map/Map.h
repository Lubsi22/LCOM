#ifndef _MAP_H_
#define _MAP_H_

#include "src/Model/Elements/Earth.h"
#include "src/Model/Elements/player.h"
typedef struct {
    size_t count_earth;
    Player *player;
    Earth **earth;
} Map;

int Number_block();

Map *new_Map(void);
void delete_Map(Map *m);


#endif
