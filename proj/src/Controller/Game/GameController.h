#ifndef _GAMECONTROLLER_H_
#define _GAMECONTROLLER_H_

#include "src/include.h"
#include "CursorController.h"
#include "PlayerController.h"
#include "src/GUI/gui.h"
#include "MapController.h"

typedef struct {
    Cursor *cursor;
    Player *player;
} GameContext;

static GameContext ctx;

void gamecontroller_init();
void gamecontroller_exit();
Cursor *get_cursor();
Player *get_player();

extern bool waiting_mouse;
extern bool waiting_keyboard;
extern uint8_t scan_code[2];
extern uint8_t size;

void update_Keyboard();
void update_Mouse();
void update_Timer();

#endif
