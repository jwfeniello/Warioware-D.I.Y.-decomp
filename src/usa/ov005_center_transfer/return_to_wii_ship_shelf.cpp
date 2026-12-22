#include "wwdiy/center.h"
#include "wwdiy/decls/main_menu_ui.h"
#include "wwdiy/decls/ov005_center_transfer.h"
class CallbackOwner;
typedef void (CallbackOwner::*Callback)();
extern "C" int SetTopScreen(...);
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
