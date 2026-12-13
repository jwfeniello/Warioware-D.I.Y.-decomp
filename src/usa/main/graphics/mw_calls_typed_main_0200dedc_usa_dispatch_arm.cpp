/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunDisplayObjectFrame main_0200dedc_usa_dispatch
/* NAMES END */
#include "wwdiy/display.h"

/* CDisplayObject's slot 3: one whole frame of an object (and, for a
 * container, its tree): TICK by `delta`, the touch pass with nothing
 * handled or blocked yet, UPDATE, then LAYOUT. Probably what a scene calls
 * on its root object every frame. */
extern "C" void RunDisplayObjectFrame(DisplayObject *object, int delta) {
  DISPLAY_VIRTUAL(object)->Tick(delta);
  DISPLAY_VIRTUAL(object)->Touch(0, 0);
  DISPLAY_VIRTUAL(object)->Update();
  DISPLAY_VIRTUAL(object)->Layout();
}
