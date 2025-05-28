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

Player* get_player(){
    return mc->map->player;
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

void add(MapController *mc, ElementType type , Position position, int16_t width, int16_t height, bool block_up){
    size_t last = mc->map->count_elements;
    mc->map->count_elements++;
    mc->map->elements = realloc(mc->map->elements, last * sizeof(*mc->map->elements));
    mc->map->elements[last] = new_Element(type, position, width, height, block_up);
}

void delete(MapController *mc, size_t idx){
    if (idx >= mc->map->count_elements) {
        return;
    }

    delete_Element(mc->map->elements[idx]);

    for (size_t i = idx; i < mc->map->count_elements - 1; i++) {
        mc->map->elements[i] = mc->map->elements[i + 1];
    }

    mc->map->count_elements--;
    mc->map->elements = realloc(mc->map->elements, mc->map->count_elements * sizeof(*mc->map->elements));
}

void check_up(MapController *mc){
    size_t count = mc->map->count_elements;

    for(size_t i = 0; i< count; i++){
        mc->map->elements[i]->block_up = false;
    }


    for(size_t i = 0; i< count -1; i++){
        Element *e1 = mc->map->elements[i];

        for(size_t j = 0; j< count ; j++ ){
            if(j!= i){
                Element *e2 = mc->map->elements[j];
                if(CollisionTop(e1->position, e1->width, e1->height, e2->position, e2->width, e2->height)){
                    e1->block_up = true;
                }
            }
        }
    }
}
