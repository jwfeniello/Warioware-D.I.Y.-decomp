/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CreateSceneManager main_02027ff8_usa_AttachSceneResource
#define OperatorNew target_02002840
#define vtable_CGameSceneFactory target_020c0c20
#define AttachChildToVector_0200189c target_0200189c
/* NAMES END */
#include "wwdiy/scene_manager.h"
typedef unsigned char u8;
extern "C" {
void *OperatorNew(unsigned);
extern char vtable_CGameSceneFactory;       /* CGameSceneFactory's vtable */
void *target_020021d4(void *, struct SceneFactory *, int);
void *AttachChildToVector_0200189c(void *, void *);
}

/* Builds the scene manager of the app: a CGameSceneFactory (4 bytes, only
 * its vtable) and the SceneManager (ConstructSceneManager, 0x020021d4)
 * that starts with `rootMode`, attaches it as a child of the app and keeps
 * it in GameApp.manager. */
extern "C" void CreateSceneManager(GameApp *app, int rootMode) {
  void *manager = OperatorNew(SCENE_MANAGER_SIZE);
  if (manager) {
    struct SceneFactory *factory = (struct SceneFactory *)OperatorNew(sizeof(struct SceneFactory));
    if (factory)
      factory->vtable = &vtable_CGameSceneFactory;
    manager = target_020021d4(manager, factory, rootMode);
  }
  app->manager = (SceneManager *)AttachChildToVector_0200189c(app, manager);
}
