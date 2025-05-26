#ifndef _BACKPACK_H_
#define _BACKPACK_H_

#include "src/include.h"
#include "src/Model/Elements/Earth.h"


typedef struct{
    size_t count_Earth;
    size_t capacity;
} Backpack;

Backpack *new_Backpack(size_t initial_capacity);
void delete_Backpack(Backpack *b);

void Backpack_add(Backpack *b);
Earth *Backpack_remove(Backpack *b, Position pos);


#endif

