#ifndef _CURSOR_H_
#define _CURSOR_H_

#include "src/Model/Position.h"
#include "src/include.h"

typedef struct
{
    Position position;

} Cursor;

Cursor *new_cursor(Position position);
void delete_Cursor(Cursor *c);

Position get_position(Cursor *c);



#endif
