#ifndef _GAMECONTROLLER_H_
#define _GAMECONTROLLER_H_

#include "src/include.h"
#include "CursorController.h"
#include "src/GUI/gui.h"

typedef struct {
    Cursor *cursor;
} GameContext;

static GameContext ctx;

void gamecontroller_init();
Cursor *get_cursor();

extern bool waiting_mouse;

void update_Keyboard();
void update_Mouse();
void update_Timer();

#endif
