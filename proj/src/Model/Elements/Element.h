#ifndef _ELEMENT_H_
#define _ELEMENT_H_

#include "src/include.h"
#include "src/Model/Position.h"
#include "src/Model/Elements/Type.h"

typedef enum {
    ELEMENT_EARTH,
    ELEMENT_TREE,
    ELEMENT_WOOD,
    ELEMENT_BEDROCK,
    ELEMENT_NONE,
} ElementType;

typedef enum {
    TREE_SAPPLING,
    TREE_MEDIUM,
    TREE_FINAL_STAGE,
} TreeGrowthStage;

typedef struct {
    TreeGrowthStage growth_stage;
    int16_t tree_age;
} TreeData;

typedef struct {
    ElementType type;
    Position position;
    int16_t width, height;
    bool block_up;
    union {
        TreeData tree;
    } data;
} Element;

Element *new_Element(ElementType type, Position position, int16_t width, int16_t height, bool block_up);
void delete_Element(Element *e);

#endif
