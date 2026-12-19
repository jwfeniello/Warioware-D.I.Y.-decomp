/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReturnToWiiShipShelf ov005_021ea190_usa_native_null
#define CancelPromptWindow target_020387d4
#define SetTopScreen target_021fa5b0
#define SetCenterStep target_021fc004
#define OpenShelf target_021fcbf4
/* NAMES END */
#include "wwdiy/center.h"
class CallbackOwner;
typedef void (CallbackOwner::*Callback)();
extern "C" int CancelPromptWindow(...);
extern "C" int SetTopScreen(...);
extern "C" int SetCenterStep(...);
extern "C" int OpenShelf(...);

/* The carrier is home from the Wii: closes "Transmitting...", shows the
 * room and the shelf of the kind just shipped. The null callback is a real
 * member pointer here, which compiles differently from gNoCallback. */
extern "C" void ReturnToWiiShipShelf(CenterScene *scene) {
    CancelPromptWindow(scene);
    SetCenterStep(scene, 0, static_cast<Callback>(0));
    SetTopScreen(scene, 1);
    OpenShelf(scene, 0U, 1, scene->productKind, -1);
}
