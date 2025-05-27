#include "MapController.h"

void MapInit(){
    mc = new_MapController();
    Hours = 0;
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
