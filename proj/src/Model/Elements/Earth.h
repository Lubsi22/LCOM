#ifndef _EARTH_H_
#define _EARTH_H_

#include "src/include.h"
#include "src/Model/Position.h"


typedef struct {
    Position position;
    int16_t width, height;
    bool block_up;
} Earth;

Earth *new_Earth(Position position, int16_t width, int16_t height, bool block_up);
void delete_Earth(Earth *e);

#endif
