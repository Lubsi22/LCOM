#ifndef _MAP_CONTROLLER_H_
#define _MAP_CONTROLLER_H_

#include "src/include.h"
#include "src/Model/Map/Map.h"

typedef struct{
    Map *map;

} MapController;

static MapController *mc;
static uint32_t Hours;

void MapInit();
MapController *get_MapController();
MapController *new_MapController(void);
void delete_MapController();
void update_map();


#endif
