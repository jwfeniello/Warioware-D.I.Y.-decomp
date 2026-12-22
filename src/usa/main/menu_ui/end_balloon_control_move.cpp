#include "wwdiy/menu_ui.h"
#include "wwdiy/decls/main_graphics.h"
typedef int s32;

class CallbackOwner;
typedef void (CallbackOwner::*Callback)();

/* The end of a tutorial balloon control's move (every entry of the
 * balloon's callback table data_020c210c is this function): keeps the
 * control where its motion left it (MoveMotionIntoPosition) and
 * clears its done callback. */
extern "C" void EndBalloonControlMove(TutorialBalloon *balloon, MenuSprite *control) {
    MoveMotionIntoPosition(control);
    *(Callback *)&control->done = 0;
}
