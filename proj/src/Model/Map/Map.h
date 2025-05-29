#ifndef _MAP_H_
#define _MAP_H_

#include"src/Model/Elements/Element.h"
#include "src/Model/Elements/player.h"
#include "src/Model/Map/Sun.h"
#include "src/Model/Map/Moon.h"
#include "src/Model/Map/Cloud.h"


typedef struct {
    Element **elements;
    size_t count_elements;
    Sun sun;
    Moon moon;
    Cloud cloud;
    Cloud cloud2;
    Player *player;
} Map;

int Number_block();

Map *new_Map(void);
void delete_Map(Map *m);


#endif
