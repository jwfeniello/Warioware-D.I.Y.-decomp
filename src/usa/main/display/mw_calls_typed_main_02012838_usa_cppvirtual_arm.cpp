/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructActiveMessage main_02012838_usa_cppvirtual
#define DestructDisplayContainerBase target_02011b80
/* NAMES END */
#include "wwdiy/display.h"

extern "C" void DestructDisplayContainerBase(DisplayContainer *container);

/* CActiveMessage's vtable (gActiveMessageVtable). */
#define gActiveMessageVtable target_020c07b4
extern "C" const DisplayMethods gActiveMessageVtable[];

/* CActiveMessage's destructor (vtable slot 0): deletes its characters
 * (its REMOVE_ALL, SwapWidgetListEntries), then runs the container's
 * destructor. */
extern "C" DisplayContainer *DestructActiveMessage(DisplayContainer *container)
{
  container->object.methods = gActiveMessageVtable;
  DISPLAY_VIRTUAL(container)->RemoveAll();
  DestructDisplayContainerBase(container);
  return container;
}
