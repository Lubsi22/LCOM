#include "GameController.h"

void gamecontroller_init(){
    MapInit();
    Position cur;
    cur.x = mode_info.XResolution/2;
    cur.y = mode_info.YResolution/2;
    ctx.cursor = new_cursor(cur);
    Position p;
    uint16_t height=24;
    uint16_t width=16;
    p.x=mode_info.XResolution / 2;
    p.y=600;
    bool on_ground = false;
    ctx.player = new_Player(p,width,height, on_ground, 0);
}

void gamecontroller_exit(){
    delete_Player(ctx.player);
    delete_Cursor(ctx.cursor);
    delete_MapController();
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
    timer_int_handler();
    if(counter_TIMER % 60 == 0) {
        update_map();
    }
    
    update_player();
    draw();
}
