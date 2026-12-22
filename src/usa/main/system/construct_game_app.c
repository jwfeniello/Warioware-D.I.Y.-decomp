#include "wwdiy/scene_manager.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_system.h"

extern unsigned char gGameAppVtable[];  /* CGameApp's vtable */
extern unsigned char gGameAppTaskVtable[];  /* ... for its Task */
void ConstructCompositeInPlace(GameApp *app, void *vtables);

/* The constructor of gGameApp, the application object: no scene manager yet,
 * frames not counted, and the soft reset (L + R + START + SELECT) allowed. */
GameApp *ConstructGameApp(GameApp *app)
{
  ConstructTask(&app->task);
  ConstructCompositeInPlace(app, gGameAppConstructionVtables);
  app->vtable = gGameAppVtable;
  app->task.vtable = gGameAppTaskVtable;
  app->manager = 0;
  app->unknown14 = 0;
  app->frames = 0;
  app->countFrames = 0;
  app->frameReady = 0;
  app->resetEnabled = 1;
  return app;
}
