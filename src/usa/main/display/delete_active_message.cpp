#include "wwdiy/display.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_system.h"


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
