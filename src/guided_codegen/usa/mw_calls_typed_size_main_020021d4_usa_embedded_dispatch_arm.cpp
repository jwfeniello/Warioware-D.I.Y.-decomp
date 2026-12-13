/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructSceneManager main_020021d4_usa_embedded_dispatch
#define ConstructTask target_0200138c
#define CreateSceneForMode target_02002620
/* NAMES END */
#include "wwdiy/system.h"
typedef unsigned int u32;
typedef unsigned char u8;

extern u8 target_020bfdd0[];       /* the scene manager's vtable */
extern "C" void ConstructTask(...);
extern "C" void CreateSceneForMode(...);

/* The scene's virtual slots up to the one called here. */
struct SceneObject {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual void method_3();
    virtual int enter(...);        /* slot 4: the scene starts */
};

/* The scene manager's constructor: builds the Task base, clears the stack,
 * the requests and the parameters, sets the modes to SCENE_NO_MODE, then
 * builds the scene of `firstMode` with the factory and starts it. The two
 * clearing loops keep the shapes of the matched source. */
extern "C" SceneManager *ConstructSceneManager(SceneManager *manager,
                                                  SceneFactory *factory,
                                                  int firstMode)
{
  int i;
  int next;

  ConstructTask((unsigned int)manager);
  manager->task.vtable = (void *)target_020bfdd0;
  manager->active = 0;
  manager->factory = factory;
  i = 0;
  do {
    manager->suspended[i] = 0;
    next = i + 1;
    manager->modes[i] = 0;
    i = next;
  } while (next < SCENE_STACK_DEPTH);
  manager->depth = 0;
  manager->nextMode = SCENE_NO_MODE;
  manager->previousMode = SCENE_NO_MODE;
  manager->rootMode = SCENE_NO_MODE;
  manager->destination = SCENE_NO_MODE;
  i = 0;
  for (;;) {
    manager->parameters[i] = 0;
    ++i;
    if (!(i < SCENE_PARAMETERS)) break;
  }
  manager->replace = 0;
  manager->push = 0;
  manager->pop = 0;
  manager->unwind = 0;
  manager->reset = 0;
  manager->keep = 0;
  CreateSceneForMode(manager, firstMode);
  manager->active->enter();
  return manager;
}
