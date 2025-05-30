#include "Backpack.h"

Backpack *new_Backpack(size_t initial_capacity) {
  Backpack *b = malloc(sizeof(*b));
  if (!b)
    return NULL;

  b->selected = 0;
  b->capacity = initial_capacity;
  for (int i = 0; i < BACKPACK_SIZE; i++) {
    b->slots[i] = ITEM_NONE;
    b->quantity[i] = 0;
  }
  return b;
}
void delete_Backpack(Backpack *b) {
  free(b);
}

void Backpack_add(Backpack *b, Element *element) {
  ElementType element_type = element->type;
  ItemType type = elementType_to_itemType(element_type);
  if (type == ITEM_NONE)
    return;

  for (int i = 0; i < BACKPACK_SIZE; i++) {
    if (b->slots[i] == type && b->quantity[i] < b->capacity) {
      switch (element_type) {
        case ELEMENT_EARTH:
          if (b->quantity[i] < b->capacity) {
            b->quantity[i]++;
            return;
          }
          break;
        case ELEMENT_TREE:
          if (element->data.tree.growth_stage == TREE_SAPPLING) {
            if (b->quantity[i] < b->capacity) {
              b->quantity[i]++;
              return;
            }
            break;
          }
          else if (element->data.tree.growth_stage == TREE_MEDIUM) {
            if (b->quantity[i] < b->capacity) {
              b->quantity[i]++;
              return;
            }
            break;
          }
          else if (element->data.tree.growth_stage == TREE_FINAL_STAGE) {
            if (b->quantity[i] + 2 <= b->capacity) {
              b->quantity[i] += 2;
              return;
            }
            break;
          }
        default:
          break;
      }
    }
  }

  for (int i = 0; i < BACKPACK_SIZE; i++) {
    if (b->slots[i] == ITEM_NONE) {
        b->slots[i] = type;
      switch (element_type) {
        case ELEMENT_EARTH:
          b->quantity[i] = 1;
          return;
          break;
        case ELEMENT_TREE:
          if (element->data.tree.growth_stage == TREE_SAPPLING) {
            b->quantity[i] = 1;
            return;
            break;
          }
          else if (element->data.tree.growth_stage == TREE_MEDIUM) {
            b->quantity[i] = 1;
            return;
            break;
          }
          else if (element->data.tree.growth_stage == TREE_FINAL_STAGE) {
            b->quantity[i] = 2;
            return;
            break;
          }
        default:
          break;
      }
    }
  }
}

bool Backpack_remove(Backpack *b, ItemType type) {
  for (int i = 0; i < BACKPACK_SIZE; i++) {
    if (b->slots[i] == type && b->quantity[i] > 0) {
      b->quantity[i]--;
      if (b->quantity[i] == 0)
        b->slots[i] = ITEM_NONE;
      return true;
    }
  }
  return false;
}

void backpack_select(Backpack *b, int slot) {
  if (slot >= 0 && slot <= BACKPACK_SIZE)
    b->selected = slot - 1;
}

bool backpack_use_selected(Backpack *b) {
  int sel = b->selected;
  if (b->slots[sel] == ITEM_NONE || b->quantity[sel] == 0)
    return false;

  b->quantity[sel]--;
  if (b->quantity[sel] == 0)
    b->slots[sel] = ITEM_NONE;
  return true;
}

ItemType elementType_to_itemType(ElementType etype) {
  switch (etype) {
    case ELEMENT_EARTH: return ITEM_EARTH;
    case ELEMENT_TREE: return ITEM_WOOD;
    case ELEMENT_WOOD: return ITEM_WOOD;
    default: return ITEM_NONE;
  }
}

ElementType itemType_to_elementType(ItemType itype) {
  switch (itype) {
    case ITEM_EARTH: return ELEMENT_EARTH;
    case ITEM_WOOD: return ELEMENT_WOOD;
    default: return ELEMENT_NONE;
  }
}
