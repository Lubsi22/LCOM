#include "Backpack.h"

Backpack *new_Backpack(size_t initial_capacity){
    Backpack *b = malloc(sizeof(*b));
    if(!b) return NULL;

    b->capacity = initial_capacity;
    b->count_Earth = 0;
    return b;
}
void delete_Backpack(Backpack *b){
    free(b);
}

void Backpack_add(Backpack *b){
    if(b->count_Earth < b->capacity){
        b->count_Earth++;
    }
    
}
Earth *Backpack_remove(Backpack *b, Position pos){
    if(b->count_Earth > 0){
        b->count_Earth--;
        return new_Earth(pos,32,32,false);
    }
    return NULL;
}
