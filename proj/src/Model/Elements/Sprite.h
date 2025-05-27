#pragma once
#include <lcom/lcf.h>

#include "src/Model/Position.h"

typedef struct sprite_t
{
    uint8_t *video_map;     // pointer to the sprite map
    Position position;
    uint16_t width;         // width of the sprite
    uint16_t height;        // height of the sprite
    uint8_t bits_per_pixel; // bits per pixel
} sprite_t;
