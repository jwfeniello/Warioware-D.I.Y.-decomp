/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetControlVisibility main_0200ea20_usa_SetControlVisibility
/* NAMES END */
#include "wwdiy/display.h"

/* Shows or hides an object; hiding also clears its touch state (inside,
 * touching, held), so a hidden object lets go of the touch. */
extern "C" void SetControlVisibility(DisplayObject *object, unsigned char visible) {
  object->flags.visible = visible;
  if (!object->flags.visible) {
    object->flags21.touching = 0;
    object->flags21.inside = 0;
    object->flags21.held = 0;
  }
}
