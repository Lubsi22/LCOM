#include "CursorController.h"

static bool Remove_Block(Position p, Position o, int16_t Ow, int16_t Oh) {
  if ((p.x < o.x) || (p.x > o.x + Ow))
    return false;
  if ((p.y < o.y) || (p.y > o.y + Oh))
    return false;

  return true;
}

static bool AABB(Position p, int16_t Pw, int16_t Ph, Position o, int16_t Ow, int16_t Oh){
    if((p.x + Pw < o.x) ||(p.x > o.x + Ow)) return false;
    if((p.y+ Ph < o.y) || (p.y > o.y + Oh)) return false;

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
    if (Remove_Block(pos, e->position, e->width, e->height)) {
      cc.collision = true;
      cc.idx = i;
      return cc;
    }
  }
  return cc;
}

static bool delete_block(CursorController cc, MapController *mc) {
  if (cc.collision) {
    delete (mc, cc.idx);
    return true;
  }
  return false;
}

bool can_place_block(Position pos, MapController *mc) {

  if (pos.y + 32 >= mode_info.YResolution)
    return true;

  for (size_t i = 0; i < mc->map->count_earth; i++) {
    Earth *e = mc->map->earth[i];
    if (
      //Baixo
      (e->position.x == pos.x && e->position.y == pos.y + 32) ||
      // Cima
      (e->position.x == pos.x && e->position.y == pos.y - 32) ||
      // Esqueda
      (e->position.x == pos.x - 32 && e->position.y == pos.y) ||
      // Direita
      (e->position.x == pos.x + 32 && e->position.y == pos.y)) {
      return true;
    }
  }
  return false;
}

static void add_block(Backpack *b, MapController *mc) {
  Position aligned_pos;
  aligned_pos.x = (get_cursor()->position.x / 32) * 32;
  aligned_pos.y = (get_cursor()->position.y / 32) * 32;
  if(AABB(aligned_pos, 32, 32, get_player()->position, get_player()->width, get_player()->height))
    return;
  if (!can_place_block(aligned_pos, mc))
    return;
  Earth *e = new_Earth(aligned_pos, 32, 32, false);
  Backpack_remove(b);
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
      check_up(mc);
    }
  }
  else if (mouse_reading.elem.rb) {
    Backpack *b = get_player()->backpack;
    if (b->count_Earth > 0) {
      add_block(b, mc);
      check_up(mc);
    }
  }
}
