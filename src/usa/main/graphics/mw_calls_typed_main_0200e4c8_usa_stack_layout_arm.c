/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplyDisplayLayout main_0200e4c8_usa_stack_layout
#define SetMotionOffset target_0200e560
/* NAMES END */
#include "wwdiy/display.h"

void SetMotionOffset(DisplayObject *object, short x, short y);

/* CDisplayObject's APPLY_LAYOUT (vtable slot 14): takes position, touch
 * size and five callbacks from a layout record, with `receiver` as the
 * object the callbacks run on, and clears the motion offset. */
void ApplyDisplayLayout(DisplayObject *object, const DisplayLayout *record, void *receiver) {
  object->layout = record;
  SetMotionOffset(object, 0, 0);
  /* Both values are loaded before either store; plain assignments compile
   * in another order. */
  {
    int y = record->y, x = record->x;
    object->x = x;
    object->y = y;
  }
  {
    int y = record->touchHeight, x = record->touchWidth;
    object->touchWidth = x;
    object->touchHeight = y;
  }
  object->receiver = receiver;
  object->callback64 = record->callback64;
  object->press = record->press;
  object->release = record->release;
  object->leave = record->leave;
  object->callback84 = record->callback84;
}
