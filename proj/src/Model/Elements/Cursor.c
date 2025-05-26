#include "Cursor.h"

Cursor *new_cursor(Position position, int16_t width, int16_t height){
    
    Cursor *c = malloc(sizeof(*c));
    if( c== NULL){
        return NULL;
    }
    c->position = position;
    c->width = width;
    c->height = height;
    return c;
}
void delete_Cursor(Cursor *c){
    free(c);
}

Position get_position(Cursor *c){
    return c->position;
}
