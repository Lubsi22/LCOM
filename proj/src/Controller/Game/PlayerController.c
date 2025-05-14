#include "PlayerController.h"

void update_player() {
    // Apply gravity
    if (!get_player()->on_ground) {
        get_player()->vy += GRAVITY;
    }

    // Apply horizontal movement from key state
    if (left_pressed && !right_pressed) {
        get_player()->vx = -MOVE_SPEED;
    } else if (right_pressed && !left_pressed) {
        get_player()->vx = MOVE_SPEED;
    } else {
        get_player()->vx = 0;
    }
    get_player()->position.x += get_player()->vx;
    get_player()->position.y += get_player()->vy;

    // Floor collision
    int floor_y = mode_info.YResolution - 100;
    if (get_player()->position.y + get_player()->height >= floor_y) {
        get_player()->position.y = floor_y - get_player()->height;
        get_player()->vy = 0;
        get_player()->on_ground = true;
    } else {
        get_player()->on_ground = false;
    }

    // Screen boundaries
    if (get_player()->position.x < 0) get_player()->position.x = 0;
    if (get_player()->position.x + get_player()->width > mode_info.XResolution)
        get_player()->position.x = mode_info.XResolution - get_player()->width;
}

void handle_player_input(uint8_t scan_code[2]) {
    if (scan_code[0] == 0xE0) {
        switch (scan_code[1]) {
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
                if (get_player()->on_ground) {
                    get_player()->vy = JUMP_VELOCITY;
                    get_player()->on_ground = false;
                }
                break;
        }
    } else {
        switch (scan_code[0])
        {
        case 0x1E: // A Make
            left_pressed = true;
            break;
        case 0x20: // D Make
            right_pressed = true;
            break;
        case 0x39: // Jump space
            if (get_player()->on_ground) {
                    get_player()->vy = JUMP_VELOCITY;
                    get_player()->on_ground = false;
            }
            break;
        case 0x9E: // A Break
            left_pressed = false;
            break;
        case 0xA0: // D Break
            right_pressed = false;
            break;
        default:
            break;
        }
    }

}

