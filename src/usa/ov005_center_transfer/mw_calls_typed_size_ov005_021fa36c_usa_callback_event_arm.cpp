/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishStockProduct ov005_021fa36c_usa_callback_event
#define gSaveManager target_021a2d24
#define GetKindIndex target_0220247c
#define LoadShelfHeaders target_0202b44c
#define PressShelfBack target_021f9f98
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern "C" int gCenterCrateKind;
extern "C" SaveManager gSaveManager;
extern "C" int GetKindIndex(int kind);
extern "C" void LoadShelfHeaders(SaveManager *, int kind);
extern "C" void PressShelfBack(CenterScene *, int);
typedef void (CenterScene::*Callback)();

/* The shelf with the received product has been saved: reads its headers again
 * and runs the page's onStocked, or leaves the page as Back does. */
extern "C" void FinishStockProduct(CenterScene *scene) {
  LoadShelfHeaders(&gSaveManager, GetKindIndex(gCenterCrateKind));
  CenterScene *receiver = scene;
  if (*(Callback *)&scene->onStocked) {
    (receiver->*(*(Callback *)&scene->onStocked))();
  } else
    PressShelfBack(scene, 0);
}
