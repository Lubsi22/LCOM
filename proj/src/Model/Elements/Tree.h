#ifndef _TREE_H
#define _TREE_H

#include "src/include.h"
#include "src/Model/Position.h"

typedef struct {
    Position position;
    int16_t width, height;
    bool block_up;
    int16_t days;
} Tree;

Tree *new_Tree(Position position, bool block_up);
void delete_Tree(Tree *t);

#endif
