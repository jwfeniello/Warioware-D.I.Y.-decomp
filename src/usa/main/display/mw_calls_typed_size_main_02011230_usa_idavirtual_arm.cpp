/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RemoveDisplayChild main_02011230_usa_idavirtual
#define GetDisplayChild target_0201168c
/* NAMES END */
#include "wwdiy/display.h"

extern "C" DisplayObject *GetDisplayChild(DisplayContainer *container, unsigned int index);

/* CDisplayObjectContainer's REMOVE_CHILD (vtable slot 16): finds `child`
 * among the children and removes it with REMOVE_CHILD_AT. Returns the
 * child, or 0 when it is not attached. */
extern "C" DisplayObject *RemoveDisplayChild(DisplayContainer *container, DisplayObject *child)
{
  unsigned int i;

  for (i = 0; i < container->children.size; ++i)
  {
    if (GetDisplayChild(container, i) == child)
    {
      DISPLAY_VIRTUAL(container)->RemoveChildAt(i);
      return child;
    }
  }
  return 0;
}
