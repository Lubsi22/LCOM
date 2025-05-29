#include "Cloud.h"

Cloud *new_Cloud(Position position, int16_t width, int16_t height){
    Cloud *cl = malloc(sizeof(*cl));

    if( cl == NULL){
        return NULL;
    }
    cl->position = position;
    cl->width = width;
    cl->height = height;

    
    return cl;
}

void delete_Cloud(Cloud *cl){
    free(cl);
}
