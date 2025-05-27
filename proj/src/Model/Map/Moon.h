#ifndef _MOON_H_
#define _MOON_H_

#include <stdint.h>
#include <stdbool.h>

#include "src/include.h"
#include "src/Model/Position.h"

typedef struct {
    Position position;
    int16_t width, height;
} Moon;

Moon *new_Moon(Position position, int16_t width, int16_t height);
void delete_Moon(Moon *mn);

Position get_Moon_Position(Moon *mn);

#endif
