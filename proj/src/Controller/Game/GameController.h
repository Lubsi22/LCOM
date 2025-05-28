#ifndef _GAMECONTROLLER_H_
#define _GAMECONTROLLER_H_

#include "src/include.h"
#include "CursorController.h"
#include "PlayerController.h"
#include "src/GUI/gui.h"
#include "MapController.h"
#include "src/Controller/Game/BackpackController.h"

typedef struct {
    Cursor *cursor;
} GameContext;

static GameContext ctx;
extern GameState gamestate;

struct sprite_t;
bool is_button_clicked(sprite_t *button, Position cursor_pos);
void update_menu(void);
void draw_menu(void);

void gamecontroller_init();
void gamecontroller_exit();
Cursor *get_cursor();
Player *get_player();

extern bool waiting_mouse;
extern bool waiting_keyboard;
extern uint8_t scan_code[2];
extern uint8_t size;
void update_game();
void draw_menu();
void draw_game();

void update_Keyboard();
void update_Mouse();
void update_Timer();

#endif
