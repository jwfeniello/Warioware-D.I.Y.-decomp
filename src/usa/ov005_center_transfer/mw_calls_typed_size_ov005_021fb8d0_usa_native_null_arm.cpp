/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HideBoardPaper ov005_021fb8d0_usa_native_null
#define SetControlVisibility target_0200ea20
/* NAMES END */
#include "wwdiy/center_exchange.h"
class CallbackOwner;
typedef void (CallbackOwner::*Callback)();
extern "C" int SetControlVisibility(...);

/* Takes a paper off the board: hides the list and drops its step and the
 * callback at 0xAC, which scroll the board's screens with it. */
extern "C" void HideBoardPaper(CenterScene *scene, MenuList *list) {
    *(Callback *)&list->step = 0;
    *(Callback *)list->padAC = 0;
    SetControlVisibility((void *) list, 0);
}
