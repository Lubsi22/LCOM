#include "Earth.h"


Earth *new_Earth(Position position, int16_t width, int16_t height, bool block_up){
    Earth *e = malloc(sizeof(*e));
    if (!e) return NULL;
    e->position = position;
    e->width    = width;
    e->height   = height;
    e->block_up = block_up;
    return e;
}

void delete_Earth(Earth *e){
    free(e);
}
