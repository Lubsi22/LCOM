#ifndef _BACKPACK_H_
#define _BACKPACK_H_

#include "src/include.h"
#include "src/Model/Elements/Type.h"
#include "src/Model/Elements/Element.h"

#define BACKPACK_SIZE 5

typedef struct{
    int16_t selected;
    ItemType slots[BACKPACK_SIZE];
    size_t quantity[BACKPACK_SIZE];
    size_t capacity;
} Backpack;

Backpack *new_Backpack(size_t initial_capacity);
void delete_Backpack(Backpack *b);

void Backpack_add(Backpack *b, ElementType element_type);
bool Backpack_remove(Backpack *b, ItemType item_type);

void backpack_select(Backpack *b, int slot);
bool backpack_use_selected(Backpack *b);


ItemType elementType_to_itemType(ElementType etype);
ElementType itemType_to_elementType(ItemType itype);

#endif

