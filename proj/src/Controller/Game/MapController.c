#include "MapController.h"

static bool CollisionTop(Position p, int16_t Pw, int16_t Ph, Position o, int16_t Ow, int16_t Oh){
    if(p.y == o.y + Oh) {
        if (p.x < o.x + Ow && p.x + Pw > o.x) {
            return true;
        }
    }

    return false;
}

void MapInit(){
    mc = new_MapController();
    check_up(mc);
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

void check_up(MapController *mc){
    size_t count = mc->map->count_earth;

    for(size_t i = 0; i< count; i++){
        mc->map->earth[i]->block_up = false;
    }

    
    for(size_t i = 0; i< count -1; i++){
        Earth *e1 = mc->map->earth[i];

        for(size_t j = 0; j< count ; j++ ){
            if(j!= i){
                Earth *e2 = mc->map->earth[j];
                if(CollisionTop(e1->position, e1->width, e1->height, e2->position, e2->width, e2->height)){
                    e1->block_up = true;
                }
            }
        }
    }
}

void update_map(){
    Hours++;
    if(Hours < 120){
        mc->map->sun.position.x -= 4;
        mc->map->sun.position.y -= 4;
    }
    else if(Hours < 240){
        mc->map->sun.position.x -= 4;
        mc->map->sun.position.y += 4;
    }
    else if(Hours < 360){
        mc->map->sun.position.x += 4;
        mc->map->sun.position.y += 4;
    }
    else if(Hours < 480){
        mc->map->sun.position.x += 4;
        mc->map->sun.position.y -= 4;
    }
    else{
        Hours = 0;
    }

}

