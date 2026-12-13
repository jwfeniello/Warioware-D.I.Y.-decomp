/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScrollCaseAndNotify main_02040c88_usa_callback_event
#define gNoCallback target_020bfc00
#define ScrollCase target_02040d04
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
struct Receiver {};
typedef void (Receiver::*Callback)(void *);
extern "C" Callback gNoCallback;
extern "C" void ScrollCase(CreationCase *box, MenuSprite *control);

/* Scrolls and clips the case by the control (ScrollCase),
 * clears the control's step and done callbacks, then runs the case's
 * onScroll. */
extern "C" void ScrollCaseAndNotify(CreationCase *box, MenuSprite *control)
{
    ScrollCase(box, control);
    if (control) {
        *(Callback *)&control->step = gNoCallback;
        *(Callback *)&control->done = gNoCallback;
    }
    Receiver *receiver;
    if (*(Callback *)&box->onScroll && (receiver = (Receiver *)box->receiver) != 0) {
        (receiver->*(*(Callback *)&box->onScroll))(box);
    }
}
