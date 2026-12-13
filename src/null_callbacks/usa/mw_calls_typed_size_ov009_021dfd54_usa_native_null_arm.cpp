/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StopScrollBarPaging ov009_021dfd54_usa_native_null
/* NAMES END */
#include "wwdiy/message_board.h"

/* The stored callbacks are written as null C++ member function pointers;
 * storing gNoCallback compiles differently. */
class CallbackOwner;
typedef void (CallbackOwner::*Callback)();

/* The scroll bar track is let go (BOARD_HANDLER_PAGE_STOP): clears the
 * release callbacks and the repeat step PageScrollBarAtTouch set. */
extern "C" void StopScrollBarPaging(MessageBoard *board, MenuSprite *track) {
    *(Callback *)&track->release = 0;
    *(Callback *)&track->leave = 0;
    *(Callback *)&track->step = 0;
}
