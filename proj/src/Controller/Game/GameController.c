#include "GameController.h"

void gamecontroller_init(){
    Position p;
    p.x = mode_info.XResolution/2;
    p.y = mode_info.YResolution/2;
    ctx.cursor = new_cursor(p);
}

Cursor *get_cursor(){
    return ctx.cursor;
}

void update_Keyboard(){
    kbc_ih();
}
void update_Mouse(){
    mouse_ih();
    if(!waiting_mouse){
        waiting_mouse = true;
        MoveCursor(get_cursor(), get_mouse_reading());
    }
}
void update_Timer(){
    draw();
}
