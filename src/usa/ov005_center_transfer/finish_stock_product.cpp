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
