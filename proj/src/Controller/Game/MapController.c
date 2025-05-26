#include "MapController.h"

void MapInit(){
    mc = new_MapController();
}

MapController *get_MapController(){
    return mc;
}

MapController *new_MapController(void){
    MapController *mc = malloc(sizeof(*mc));
    if( mc == NULL){
        return NULL;
    }

    mc->map = new_Map();
    return mc;
}
void delete_MapController(){
    delete_Map(mc->map);
    free(mc);
}

void add(MapController *mc, Earth *e){
    size_t last = mc->map->count_earth;
    mc->map->count_earth++;
    mc->map->earth = realloc(mc->map->earth , last*sizeof(*mc->map->earth));
    mc->map->earth[last] = e;
}

void delete(MapController *mc, size_t idx){
    delete_Earth(mc->map->earth[idx]);
    size_t last = mc->map->count_earth;
    for (size_t j = idx; j < last - 1; ++j) {
      mc->map->earth[j] = mc->map->earth[j + 1];
    }
    mc->map->earth[last - 1] = NULL;

    mc->map->count_earth--;
}
