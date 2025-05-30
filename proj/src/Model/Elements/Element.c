#include "Element.h"

Element *new_Element(ElementType type, Position position, int16_t width, int16_t height, bool block_up) {
    Element *e = malloc(sizeof(*e));
    if (!e) return NULL;
    e->type = type;
    e->position = position;
    e->width = width;
    e->height = height;
    e->block_up = block_up;

    switch (type) {
        case ELEMENT_TREE:
            e->data.tree.growth_stage = TREE_SAPPLING;
            e->data.tree.tree_age = 0;
            break;
        default:
            break;
    }
    return e;
}

void delete_Element(Element *e) {
    free(e);
}
