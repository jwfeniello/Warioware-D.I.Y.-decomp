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
