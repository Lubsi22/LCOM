#include "PlayerController.h"

bool left_pressed = false;
bool right_pressed = false;
bool jump = false;

static bool AABB(Position p, int16_t Pw, int16_t Ph, Position o, int16_t Ow, int16_t Oh){
    if((p.x + Pw < o.x) ||(p.x > o.x + Ow)) return false;
    if((p.y+ Ph < o.y) || (p.y > o.y + Oh)) return false;

    return true;
}


void update_player() {
    Player* pl = get_player();
    Position HorPos = pl->position;
    Position VerPos = pl->position;
    MapController *mc = get_MapController();
    if(left_pressed && !right_pressed){
        HorPos.x -= MOVE_SPEED;
    }
    else if(!left_pressed && right_pressed){
        HorPos.x += MOVE_SPEED;
    }



    bool screenCollision = false;
    if (HorPos.x < 0) {
        HorPos.x = 0;
        screenCollision = true;
    } 
    else if (HorPos.x + pl->width > mode_info.XResolution) {
        HorPos.x = mode_info.XResolution - pl->width; 
        screenCollision = true;
    }
    
    bool collision = false;
    if(!(screenCollision)){
        for(size_t i = 0; i < mc->map->count_earth; i++){
        Earth earth = mc->map->earth[i];
        Position Ep = earth.position;
        if(AABB(HorPos, pl->width, pl->height, Ep, earth.width, earth.height)){
            collision = true;
            break;
        }
    }
    }

    if (!collision) {
        pl->position.x = HorPos.x;
    }

    if(!pl->on_ground){
        pl->vy +=GRAVITY;
    }

    if(pl->on_ground && jump){
        pl->on_ground = false;
        jump = false;
        pl->vy = JUMP_VELOCITY;
    }
    VerPos.y += pl->vy;
    bool onGround = false;
    for(size_t i = 0; i < mc->map->count_earth; i++){
        Earth earth = mc->map->earth[i];
        Position Ep = earth.position;
        if(AABB(VerPos, pl->width, pl->height, Ep, earth.width,earth.height)){
            onGround = true;
            pl->on_ground = onGround;
            pl->vy = 0;
            break;
        }
    }

    if(!onGround){
        pl->position.y = VerPos.y;
    }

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
                jump = true;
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
            jump = true;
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

