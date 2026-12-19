/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructDisplayContainer main_02012908_usa_cppvirtual
#define DestructSoundPlayer target_02005b70
#define DestructMotion target_0200cd04
#define DestroyVectorStorage_02001dd4 target_02001dd4
/* NAMES END */
#include "wwdiy/display.h"

extern "C" void DestructSoundPlayer(void *sound);
extern "C" void DestructMotion(void *motion);
extern "C" void DestroyVectorStorage_02001dd4(DisplayChildVector *children);

/* CDisplayObjectContainer's vtable (gDisplayContainerVtable). */
#define gDisplayContainerVtable target_020c085c
extern "C" const DisplayMethods gDisplayContainerVtable[];

/* CDisplayObjectContainer's destructor (vtable slot 0): removes the
 * children (REMOVE_ALL), frees the vector, then the sound handle and the
 * animation. */
extern "C" DisplayContainer *DestructDisplayContainer(DisplayContainer *container)
{
  container->object.methods = gDisplayContainerVtable;
  DISPLAY_VIRTUAL(container)->RemoveAll();
  DestroyVectorStorage_02001dd4(&container->children);
  DestructSoundPlayer(container->object.sound);
  DestructMotion(container->object.motion);
  return container;
}
