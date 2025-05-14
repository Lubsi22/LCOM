#include "CursorController.h"

void MoveCursor(Cursor *c, mouse_reading_t mouse_reading){
    const int16_t dx = mouse_reading.elem.delta_x;
    const int16_t dy = mouse_reading.elem.delta_y;
    
    // sense
    const int SENS_DIV = 2;
    //nova posição
    c->position.x += dx/SENS_DIV;
    c->position.y -= dy/SENS_DIV;

    if (c->position.x < 0) c->position.x = 0;
    if (c->position.x > mode_info.XResolution - 10) c->position.x = mode_info.XResolution - 10;
    if (c->position.y < 0) c->position.y = 0;
    if (c->position.y > mode_info.YResolution - 10) c->position.y = mode_info.YResolution - 10;
            
}
