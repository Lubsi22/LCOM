#ifndef _CURSOR_H_
#define _CURSOR_H_

#include "src/Model/Position.h"
#include "src/include.h"

typedef struct
{
    Position position;
    int16_t width, height;

} Cursor;

Cursor *new_cursor(Position position, int16_t width, int16_t height);
void delete_Cursor(Cursor *c);

Position get_position(Cursor *c);



#endif
