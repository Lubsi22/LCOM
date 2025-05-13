// src/map.c

#include "map.h"
#include "libs/VBE/GPU.h"
#include "sprites.h"

#define SKY_COLOR 0x87CEEB // Sky blue
#define SUN_COLOR 0xFFD700 // Golden yellow
#define GRASS_COLOR 0x228B22 // Forest green
#define DIRT_COLOR  0x8B4513 // Saddle brown

void draw_cloud(uint16_t x, uint16_t y, uint8_t scale) {
    for (int row = 0; row < CLOUD_HEIGHT; row++) {
        for (int col = 0; col < CLOUD_WIDTH; col++) {
            uint32_t color = cloud_sprite[row][col];
            if (color != 0) {
                // Draw a scale x scale block
                for (int dy = 0; dy < scale; dy++) {
                    for (int dx = 0; dx < scale; dx++) {
                        vg_draw_pixel(x + col * scale + dx, y + row * scale + dy, color);
                    }
                }
            }
        }
    }
}

void draw_sun(uint16_t cx, uint16_t cy, uint16_t radius, uint32_t color) {
    for (int y = -radius; y <= radius; y++) {
        for (int x = -radius; x <= radius; x++) {
            if (x * x + y * y <= radius * radius) {
                vg_draw_pixel(cx + x, cy + y, color);
            }
        }
    }
}

void draw_floor(uint16_t y_start, uint16_t height) {
    uint16_t screen_width = mode_info.XResolution;

    // Draw grass (top 1/10 of the floor)
    uint16_t grass_height = height / 10;
    vg_draw_rectangle(0, y_start, screen_width, grass_height, GRASS_COLOR);

    // Draw dirt underneath
    vg_draw_rectangle(0, y_start + grass_height, screen_width, height - grass_height, DIRT_COLOR);
}


void load_map() {
    // Fill screen with blue sky
    vg_draw_rectangle(0, 0, mode_info.XResolution, mode_info.YResolution, SKY_COLOR);

    draw_sun(800, 0, 200, SUN_COLOR); // position (x, y), radius, color

    // Draw some clouds at arbitrary positions
    draw_cloud(50, 50, 6);
    draw_cloud(130, 100, 6);
    draw_cloud(300, 80, 6);
    draw_cloud(500, 60, 6);
    draw_cloud(200, 30, 6);
    draw_cloud(400, 40, 6);
    draw_cloud(450, 150, 6);

    draw_floor(mode_info.YResolution - 100, 100); // 100px tall floor at bottom
}
