#include "GameController.h"

void gamecontroller_init(){
    MapInit();
    
    Position cur;
    cur.x = mode_info.XResolution/2;
    cur.y = mode_info.YResolution/2;
    ctx.cursor = new_cursor(cur,1,1);

    Position p;
    p.x=mode_info.XResolution / 2;
    p.y=600;
    bool on_ground = false;
    ctx.player = new_Player(p, on_ground);
}

void gamecontroller_exit(){
    delete_Backpack(ctx.player->backpack);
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
}
void update_Timer(){
    if(!waiting_mouse){
        waiting_mouse = true;
        Update_Mouse(get_cursor());
    }
<<<<<<< HEAD
}
void update_Timer(){
    timer_int_handler();
    if(counter_TIMER % 60 == 0) {
        update_map();
    }
    
=======
>>>>>>> main
    update_player();
    draw();
}
