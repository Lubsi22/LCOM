#include "player.h"
#include "libs/VBE/GPU.h"
#include "libs/Mouse_Keyboard/keyboard.h"

#define PLAYER_COLOR 0x0000FF // Blue
#define GRAVITY 1
#define JUMP_VELOCITY -12
#define MOVE_SPEED 4

static Player player;
static bool left_pressed = false;
static bool right_pressed = false;

void init_player() {
    player.width = 16;
    player.height = 24;
    player.x = mode_info.XResolution / 2;
    player.y = mode_info.YResolution - 100 - player.height; // top of floor
    player.vx = 0;
    player.vy = 0;
    player.on_ground = true;
}

void draw_player() {
    vg_draw_rectangle(player.x, player.y, player.width, player.height, PLAYER_COLOR);
}

void update_player() {
    // Apply gravity
    if (!player.on_ground) {
        player.vy += GRAVITY;
    }

    // Apply horizontal movement from key state
    if (left_pressed && !right_pressed) {
        player.vx = -MOVE_SPEED;
    } else if (right_pressed && !left_pressed) {
        player.vx = MOVE_SPEED;
    } else {
        player.vx = 0;
    }
    player.x += player.vx;
    player.y += player.vy;

    // Floor collision
    int floor_y = mode_info.YResolution - 100;
    if (player.y + player.height >= floor_y) {
        player.y = floor_y - player.height;
        player.vy = 0;
        player.on_ground = true;
    } else {
        player.on_ground = false;
    }

    // Screen boundaries
    if (player.x < 0) player.x = 0;
    if (player.x + player.width > mode_info.XResolution)
        player.x = mode_info.XResolution - player.width;
}

void handle_player_input(uint8_t code1, uint8_t code2) {
    if (code1 == 0xE0) {
        switch (code2) {
            // Presses
            case 0x4B: // Left arrow make
                left_pressed = true;
                break;
            case 0x4D: // Right arrow make
                right_pressed = true;
                break;
            case 0xCB: // Left arrow break
                left_pressed = false;
                break;
            case 0xCD: // Right arrow break
                right_pressed = false;
                break;
            case 0x48: // Up arrow (jump)
                if (player.on_ground) {
                    player.vy = JUMP_VELOCITY;
                    player.on_ground = false;
                }
                break;
        }
    } else {
        // Handle W key make (0x11) and break (0x91)
        if (code1 == 0x11 && player.on_ground) {
            player.vy = JUMP_VELOCITY;
            player.on_ground = false;
        }
    }

}
