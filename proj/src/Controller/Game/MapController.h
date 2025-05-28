#ifndef _MAP_CONTROLLER_H_
#define _MAP_CONTROLLER_H_

#include "src/include.h"
#include "src/Model/Elements/Bgs.h"
#include "src/Model/Map/Map.h"

extern BG bg;

typedef struct{
    Map *map;

} MapController;

static MapController *mc;
static uint32_t Hours;

void MapInit();
MapController *get_MapController();
MapController *new_MapController(void);
void delete_MapController();
void add(MapController *mc, Earth *e);
void delete(MapController *mc, size_t idx);
void check_up(MapController *mc);
void update_map();


#endif

