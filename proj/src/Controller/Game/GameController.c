#include "GameController.h"

void gamecontroller_init(){
    Position cur;
    cur.x = mode_info.XResolution/2;
    cur.y = mode_info.YResolution/2;
    ctx.cursor = new_cursor(cur);
    Position p;
    uint16_t height=24;
    uint16_t width=16;
    p.x=mode_info.XResolution / 2;
    p.y=mode_info.YResolution - 100 - height;
    bool on_ground = true;
    ctx.player = new_Player(p,on_ground,width,height, 0, 0);
}

Cursor *get_cursor(){
    return ctx.cursor;
}
Player *get_player(){
    return ctx.player;
}

void update_Keyboard(){
    kbc_ih();
    handle_player_input(scan_code);
}
void update_Mouse(){
    mouse_ih();
    if(!waiting_mouse){
        waiting_mouse = true;
        MoveCursor(get_cursor(), get_mouse_reading());
    }
}
void update_Timer(){
    update_player();
    draw();
}
