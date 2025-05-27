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
bool Backpack_remove(Backpack *b){
    if(b->count_Earth > 0){
        b->count_Earth--;
        return true;
    }
    return false;
}
