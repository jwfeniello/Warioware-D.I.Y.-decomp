#include "wwdiy/display.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_system.h"

extern "C" void FreePointerVectorStorageCopy(DisplayChildVector *children);

/* CDisplayObjectContainer's vtable (gDisplayContainerVtable). */
#define gDisplayContainerVtable target_020c085c
extern "C" const DisplayMethods gDisplayContainerVtable[];

/* CDisplayObjectContainer's deleting destructor (vtable slot 1): as
 * DestructWidgetList_02012908, then frees the object. */
extern "C" DisplayContainer *DeleteDisplayContainer(DisplayContainer *container)
{
  container->object.methods = gDisplayContainerVtable;
  DISPLAY_VIRTUAL(container)->RemoveAll();
  FreePointerVectorStorageCopy(&container->children);
  DestructSoundPlayer(container->object.sound);
  DestructMotion(container->object.motion);
  OperatorDelete(container);
  return container;
}
