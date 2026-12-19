/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DeleteDisplayContainer main_020128c0_usa_cppvirtual
#define DestructSoundPlayer target_02005b70
#define DestructMotion target_0200cd04
#define DestroyVectorStorage_02001dd4 target_02001dd4
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
#include "wwdiy/display.h"

extern "C" void DestructSoundPlayer(void *sound);
extern "C" void DestructMotion(void *motion);
extern "C" void DestroyVectorStorage_02001dd4(DisplayChildVector *children);
extern "C" void OperatorDelete_02002878(void *object);

/* CDisplayObjectContainer's vtable (gDisplayContainerVtable). */
#define gDisplayContainerVtable target_020c085c
extern "C" const DisplayMethods gDisplayContainerVtable[];

/* CDisplayObjectContainer's deleting destructor (vtable slot 1): as
 * DestructWidgetList_02012908, then frees the object. */
extern "C" DisplayContainer *DeleteDisplayContainer(DisplayContainer *container)
{
  container->object.methods = gDisplayContainerVtable;
  DISPLAY_VIRTUAL(container)->RemoveAll();
  DestroyVectorStorage_02001dd4(&container->children);
  DestructSoundPlayer(container->object.sound);
  DestructMotion(container->object.motion);
  OperatorDelete_02002878(container);
  return container;
}
