#include "src/Model/Elements/Tree.h"

Tree *new_Tree(Position position, bool block_up){
    Tree *t = (Tree *) malloc(sizeof(Tree));
    if (t == NULL) {
        return NULL;
    }
    t->position = position;
    t->width = 1;
    t->height = 1;
    t->block_up = block_up;
    t->days = 0;
    return t;
}
void delete_Tree(Tree *t){
    free(t);
}
