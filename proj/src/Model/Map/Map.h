#ifndef _MAP_H_
#define _MAP_H_

#include "src/Model/Elements/Earth.h"

typedef struct {
    size_t count_earth;
    Earth **earth;

} Map;

int Number_block();

Map *new_Map(void);
void delete_Map(Map *m);


#endif

