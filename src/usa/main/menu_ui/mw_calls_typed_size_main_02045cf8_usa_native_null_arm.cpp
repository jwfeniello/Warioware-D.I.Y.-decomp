/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EndBalloonControlMove main_02045cf8_usa_native_null
#define SaveWidgetPositionAndReset target_0200ee98
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef int s32;

class CallbackOwner;
typedef void (CallbackOwner::*Callback)();
extern "C" s32 SaveWidgetPositionAndReset(...);

/* The end of a tutorial balloon control's move (every entry of the
 * balloon's callback table data_020c210c is this function): keeps the
 * control where its motion left it (SaveWidgetPositionAndReset) and
 * clears its done callback. */
extern "C" void EndBalloonControlMove(TutorialBalloon *balloon, MenuSprite *control) {
    SaveWidgetPositionAndReset(control);
    *(Callback *)&control->done = 0;
}
