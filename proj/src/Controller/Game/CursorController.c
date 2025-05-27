#include "CursorController.h"

static bool AABB(Position p, Position o, int16_t Ow, int16_t Oh) {
  if ((p.x < o.x) || (p.x > o.x + Ow))
    return false;
  if ((p.y < o.y) || (p.y > o.y + Oh))
    return false;

  return true;
}

void Update_Mouse(Cursor *c) {
  MoveCursor(c, get_mouse_reading());
  ButtonPressed(c, get_mouse_reading());
}

void MoveCursor(Cursor *c, mouse_reading_t mouse_reading) {
  const int16_t dx = mouse_reading.elem.delta_x;
  const int16_t dy = mouse_reading.elem.delta_y;
  Position pos = c->position;
  // sense
  const int SENS_DIV = 2;
  // nova posição
  pos.x += dx / SENS_DIV;
  pos.y -= dy / SENS_DIV;

  bool screenCollision = false;
  if (pos.x < 0) {
    pos.x = 0;
    screenCollision = true;
  }
  else if (pos.x + c->width > mode_info.XResolution) {
    pos.x = mode_info.XResolution - c->width;
    screenCollision = true;
  }

  if (pos.y < 0) {
    pos.y = 0;
    screenCollision = true;
  }
  else if (pos.y + c->height > mode_info.YResolution) {
    pos.y = mode_info.YResolution - c->height;
    screenCollision = true;
  }

  if (!screenCollision) {
    c->position = pos;
  }
}

static CursorController check_collision(const Position pos, const MapController *mc) {
  CursorController cc = {.idx = 0, .collision = false};
  for (size_t i = 0; i < mc->map->count_earth; i++) {
    Earth *e = mc->map->earth[i];
    if (AABB(pos, e->position, e->width, e->height)) {
      cc.collision = true;
      cc.idx = i;
      return cc;
    }
  }
  return cc;
}

static bool delete_block(CursorController cc, MapController *mc) {
  if (cc.collision) {
    delete(mc, cc.idx);
    return true;
  }
  return false;
}

static void add_block(Backpack *b,MapController *mc){
    Earth *e = Backpack_remove(b, get_cursor()->position);
    add(mc, e);
}

void ButtonPressed(Cursor *c, mouse_reading_t mouse_reading) {
  MapController *mc = get_MapController();
  Position pos = c->position;
  if (mouse_reading.elem.lb) {
    CursorController cc = check_collision(pos, mc);
    bool remove = delete_block(cc, mc);
    if (remove) {
      Backpack_add(get_player()->backpack);
    }
    check_up(mc);
  }
  else if (mouse_reading.elem.rb) {
    Backpack *b = get_player()->backpack;
    if(b->count_Earth > 0){
        add_block(b, mc);
    }
  }
}
