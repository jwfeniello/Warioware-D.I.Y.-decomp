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
