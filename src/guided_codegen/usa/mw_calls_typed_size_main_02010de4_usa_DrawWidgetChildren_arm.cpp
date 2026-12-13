/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawWidgetChildren main_02010de4_usa_DrawWidgetChildren
#define GetVectorElementPtr target_0200ffe0
/* NAMES END */
#include "wwdiy/display.h"

extern "C" void GetVectorElementPtr(DisplayObject ***end, DisplayChildVector *children);

/* CDisplayObjectContainer's DRAW (vtable slot 8): while visible and
 * shown, draws every child from the first to the last.
 * GetVectorElementPtr is the vector's end(). */
extern "C" void DrawWidgetChildren(DisplayContainer *container) {
  if (!container->object.flags.visible || !container->object.motionFlags.shown)
    return;
  DisplayObject **it = container->children.data;
  DisplayObject **end;
  while ((GetVectorElementPtr(&end, &container->children), it != end)) {
    DisplayObject *child = *it++;
    child->methods->draw(child);
  }
}
