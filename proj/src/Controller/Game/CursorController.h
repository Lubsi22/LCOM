#ifndef _CURSORCONTROLLER_H_
#define _CURSORCONTROLLER_H_

#include "src/include.h"
#include "src/Model/Elements/Cursor.h"
#include "src/Controller/Game/MapController.h"
#include "src/Controller/Game/GameController.h"
#include "src/Model/Elements/Backpack.h"

typedef struct{
   size_t idx;
   bool collision;
} CursorController;


void Update_Mouse(Cursor *c);
void MoveCursor(Cursor *c, mouse_reading_t mouse_reading);
void ButtonPressed(Cursor *c, mouse_reading_t mouse_reading);


#endif
