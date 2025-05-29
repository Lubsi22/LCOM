#include "Sun.h"

Sun *new_Sun(Position position, int16_t width, int16_t height){
    Sun *sn = malloc(sizeof(*sn));

    if( sn == NULL){
        return NULL;
    }
    sn->position = position;
    sn->width = width;
    sn->height = height;

    
    return sn;

}

void delete_Sun(Sun *sn){
    free(sn);
}
