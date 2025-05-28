#ifndef _MAP_H_
#define _MAP_H_

#include"src/Model/Elements/Element.h"
#include "src/Model/Elements/player.h"


typedef struct {
    Element **elements;
    size_t count_elements;
    Player *player;
} Map;

int Number_block();

Map *new_Map(void);
void delete_Map(Map *m);


#endif
