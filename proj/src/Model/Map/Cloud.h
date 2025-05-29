#ifndef _CLOUD_H_
#define _CLOUD_H_

#include <stdint.h>
#include <stdbool.h>

#include "src/include.h"
#include "src/Model/Position.h"

typedef struct {
    Position position;
    int16_t width, height;
} Cloud;

Cloud *new_Cloud(Position position, int16_t width, int16_t height);
void delete_Cloud(Cloud *cl);

Position get_Cloud_Position(Cloud *cl);

#endif
