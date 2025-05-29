#ifndef _SUN_H_
#define _SUN_H_

#include <stdint.h>
#include <stdbool.h>

#include "src/include.h"
#include "src/Model/Position.h"

typedef struct {
    Position position;
    int16_t width, height;
} Sun;

Sun *new_Sun(Position position, int16_t width, int16_t height);
void delete_Sun(Sun *sn);

Position get_Sun_Position(Sun *sn);

#endif
