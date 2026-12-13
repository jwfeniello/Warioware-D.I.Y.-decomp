/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearBgFlagAndCallbacks ov002_021e5390_usa_native_null
#define gScreens target_020c94f4
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/shop.h"

/* A callback of the scene's control, as a C++ pointer to member; storing
 * the null pointer clears both words. */
class CallbackOwner;
typedef void (CallbackOwner::*Callback)();

/* Turns off sub BG1 (layer bit 0x02) and clears the control's step,
 * callbackAC and done callbacks. Called by CallClearBgFlagAndCallbacks
 * (step 71) and InitControlAndSetCallback65B4 (steps 64 and 150), probably
 * when the slot widget's or stage plate's animation ends. */
extern "C" void ClearBgFlagAndCallbacks(ShopScene *, ShopControl *control) {
    gScreens[SCREEN_SUB].layers = gScreens[SCREEN_SUB].layers & ~2;
    *(Callback *)&control->step = 0;
    *(Callback *)&control->callbackAC = 0;
    *(Callback *)&control->done = 0;
}
