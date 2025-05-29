#include "GameController.h"
#include "src/GUI/gui.h"

GameState gamestate = MENU_STATE;

void gamecontroller_init() {

  Position cur;
  cur.x = mode_info.XResolution / 2;
  cur.y = mode_info.YResolution / 2;
  ctx.cursor = new_cursor(cur, 1, 1);
}

void gamecontroller_exit() {

  delete_Cursor(ctx.cursor);
  delete_MapController();
}

Cursor *get_cursor() {
  return ctx.cursor;
}


void update_Keyboard() {
  kbc_ih();
  if (gamestate == GAME_STATE) {
    handle_player_input(scan_code);
    backpack_select_item();
  }
}
void update_Mouse() {
  mouse_ih();
}

void update_Timer() {
  

  if (!waiting_mouse) {
    waiting_mouse = true;
    Update_Mouse(get_cursor(), gamestate);
  }
  switch (gamestate) {
    case MENU_STATE:
      break;
    case GAME_STATE:
    timer_int_handler();
    if(counter_TIMER % 60 == 0) {
        update_map();
    }
    update_game();
      break;

    case OPTIONS_STATE:
      break;

      case EXIT_STATE:
      break;
  }

  draw();
}

void update_game() {
  update_player();
}
