#include "Moon.h"

Moon *new_Moon(Position position, int16_t width, int16_t height){
    Moon *mn = malloc(sizeof(*mn));

    if( mn == NULL){
        return NULL;
    }
    mn->position = position;
    mn->width = width;
    mn->height = height;

    
    return mn;

}

void delete_Moon(Moon *mn){
    free(mn);
}
