#include "Earth.h"


Earth new_Earth(Position position, int16_t width, int16_t height, bool block_up){
    Earth e;
    e.position = position;
    e.width = width;
    e.height = height;
    e.block_up = block_up;
    return e;
}
