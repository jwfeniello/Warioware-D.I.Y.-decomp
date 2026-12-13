/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CreateSceneForMode main_02002620_usa_object_state
/* NAMES END */
#include "wwdiy/system.h"
typedef unsigned int u32;

/* A scene as the manager sees it (SceneBase in wwdiy/scene.h). */
struct SceneObject {
  void *vtable;
  unsigned char pad4[0x10 - 4];
  SceneManager *manager;           /* 0x10 */
  int mode;                        /* 0x14 */
  int parameters[SCENE_PARAMETERS]; /* 0x18 */
};
/* The factory: slot 0 builds the scene of a mode (CreateScene, 0x02026e10). */
typedef struct SceneObject *(*CreateSceneFunction)(struct SceneFactory *, int);
struct SceneFactory {
  CreateSceneFunction *vtable;
};

/* Builds the scene of `mode` with the factory and makes it the active
 * scene: it gets the manager and its mode, and the pending parameters,
 * which are cleared. */
void CreateSceneForMode(SceneManager *manager, int mode)
{
  int i;
  int next;

  struct SceneFactory *factory = manager->factory;
  struct SceneObject *scene = factory->vtable[0](factory, mode);
  manager->active = scene;
  scene->manager = manager;
  manager->active->mode = mode;
  i = 0;
  do {
    manager->active->parameters[i] = manager->parameters[i];
    next = i + 1;
    manager->parameters[i] = 0;
    i = next;
  } while (next < SCENE_PARAMETERS);
  return;
}
