/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DeleteActiveMessage main_02012800_usa_cppvirtual
#define DestructDisplayContainerBase target_02011b80
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
#include "wwdiy/display.h"

extern "C" void DestructDisplayContainerBase(DisplayContainer *container);
extern "C" void OperatorDelete_02002878(void *object);

/* CActiveMessage's vtable (gActiveMessageVtable). */
#define gActiveMessageVtable target_020c07b4
extern "C" const DisplayMethods gActiveMessageVtable[];

/* CActiveMessage's deleting destructor (vtable slot 1): as
 * DestructControlWithVirtualCleanup, then frees the object. */
extern "C" DisplayContainer *DeleteActiveMessage(DisplayContainer *container)
{
  container->object.methods = gActiveMessageVtable;
  DISPLAY_VIRTUAL(container)->RemoveAll();
  DestructDisplayContainerBase(container);
  OperatorDelete_02002878(container);
  return container;
}
