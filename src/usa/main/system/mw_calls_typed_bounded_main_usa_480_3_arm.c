/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructGameApp main_02027bb8_usa_typed_bounded
#define gGameAppConstructionVtables target_020c0b80
#define gGameAppVtable target_020c0cbc
#define gGameAppTaskVtable target_020c0d10
#define ConstructTask target_0200138c
#define ConstructCompositeInPlace target_02027398
/* NAMES END */
#include "wwdiy/scene_manager.h"

extern unsigned char gGameAppConstructionVtables[];  /* the base class's vtables during construction */
extern unsigned char gGameAppVtable[];  /* CGameApp's vtable */
extern unsigned char gGameAppTaskVtable[];  /* ... for its Task */
void ConstructTask(Task *task);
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
