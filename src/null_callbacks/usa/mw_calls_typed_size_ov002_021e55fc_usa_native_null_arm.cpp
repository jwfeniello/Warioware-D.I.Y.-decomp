/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetBgScrollOffsetAndClearCallbacks ov002_021e55fc_usa_native_null
#define gScreens target_020c94f4
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/shop.h"

/* A callback of the scene's control, as a C++ pointer to member; storing
 * the null pointer clears both words. */
class CallbackOwner;
typedef void (CallbackOwner::*Callback)();

/* Done callback of the stage plate's animation (step 62, set by
 * SetUpMenuEntryBadge): scrolls sub BG1 to x -68, clears the sub screen's
 * word 0x114 (gScreens + 0x23C) and the control's step, callbackAC and
 * done callbacks. */
extern "C" void SetBgScrollOffsetAndClearCallbacks(ShopScene *, ShopControl *control) {
    gScreens[SCREEN_SUB].bgScroll[1][0] = -0x44;
    SHOP_SCREEN_WORD(0x23C) = 0;
    *(Callback *)&control->step = 0;
    *(Callback *)&control->callbackAC = 0;
    *(Callback *)&control->done = 0;
}
