/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DeletingDestructSceneManager main_020020c0_usa_control
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
#include "wwdiy/system.h"
typedef unsigned int u32;
typedef unsigned char u8;

typedef int code();
/* The vtable slots used here: 1 is the deleting destructor of a scene; of
 * the factory, 1 is "a scene of this mode left" and 3 "came back". */
struct SceneObject {
  code **vtable;
  unsigned char pad4[0x14 - 4];
  int mode;                        /* 0x14 */
};
struct SceneFactory {
  code **vtable;
};
#define SCENE_DELETE 1
#define FACTORY_LEFT 1
#define FACTORY_RESUMED 3
extern u8 target_020bfdd0[];       /* the scene manager's vtable */
extern void OperatorDelete_02002878();

/* The scene manager's deleting destructor: deletes the active scene and
 * tells the factory it left, then, from the top of the stack down, tells
 * the factory each suspended mode came back, deletes its scene if it was
 * kept, and tells the factory it left; finally deletes the factory and the
 * manager itself. The repeated null tests are kept from the matched
 * source. */
SceneManager *DeletingDestructSceneManager(SceneManager *manager)
{
  struct SceneObject *active;
  int mode;
  manager->task.vtable = target_020bfdd0;
  active = manager->active;
  if (active != 0)
  {
    mode = active->mode;
    if (active != 0)
    {
      if (active != 0)
      {
        active->vtable[SCENE_DELETE](active);
      }
      manager->active = 0;
    }
    manager->factory->vtable[FACTORY_LEFT](manager->factory, mode);
  }
  manager->depth = manager->depth - 1;
  while (0 <= manager->depth)
  {
    manager->factory->vtable[FACTORY_RESUMED](manager->factory, manager->modes[manager->depth]);
    if (manager->suspended[manager->depth] != 0)
    {
      if (manager->suspended[manager->depth] != 0)
      {
        manager->suspended[manager->depth]->vtable[SCENE_DELETE](manager->suspended[manager->depth]);
      }
      manager->suspended[manager->depth] = 0;
    }
    manager->factory->vtable[FACTORY_LEFT](manager->factory, manager->modes[manager->depth]);
    manager->depth = manager->depth - 1;
  }

  if (manager->factory != 0)
  {
    OperatorDelete_02002878(manager->factory);
    manager->factory = 0;
  }
  OperatorDelete_02002878(manager);
  return manager;
}
