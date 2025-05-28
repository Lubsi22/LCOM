#include "menu.h"

bool isPressedStart = 0;
bool isPressedExit = 0;

int menu_draw_startButton() {
  uint8_t startSprite;
  switch (isPressedStart) {
    case 1:
      startSprite = ""; // TODO: enter sprite here
      break;

    case 0:
      startSprite = ""; // TODO: enter sprite here
      break;
  }

  menu_draw_button(startSprite);
}

int menu_draw_exitButton() {
  uint8_t exitSprite;
  switch (isPressedExit) {
    case 1:
      exitSprite = ""; // TODO: enter sprite here
      break;

    case 0:
      exitSprite = ""; // TODO: enter sprite here
      break;
  }

  menu_draw_button(exitSprite);
}
int menu_draw_background() {
  return draw_sprite(""); // TODO: enter background sprite here
}

int menu_draw_button(uint8_t sprite) {
  return draw_sprite(sprite);
}

int menu_draw() {

  if (menu_draw_background() != 0)
    return 1;
  if (menu_draw_startButton() != 0)
    return 1;
  if (menu_draw_exitButton() != 0)
    return 1;

  return 0;
}
