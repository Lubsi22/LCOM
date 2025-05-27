#ifndef _MAP_H_
#define _MAP_H_

#include "src/Model/Elements/Earth.h"
#include "src/Model/Map/Sun.h"
#include "src/Model/Map/Moon.h"
#include "src/Model/Map/Cloud.h"

typedef struct {
    size_t count_earth;
    Sun sun;
    Moon moon;
    Cloud cloud;
    Earth **earth;

} Map;

int Number_block();

Map *new_Map(void);
void delete_Map(Map *m);


#endif

