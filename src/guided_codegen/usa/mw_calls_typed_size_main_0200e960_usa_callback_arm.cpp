/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NotifyMotionAtStart main_0200e960_usa_callback
/* NAMES END */
#include "wwdiy/display.h"
#include "wwdiy/widget.h"
struct CallbackReceiver {};
typedef void (CallbackReceiver::*Callback)(void *);

/* Calls callbackAC when the object has keyframes and its motion is at its
 * start (time <= 0): what a reverse motion calls on reaching its start. */
extern "C" void NotifyMotionAtStart(DisplayObject *object) {
  CallbackReceiver *receiver = (CallbackReceiver *)object->receiver;
  if (receiver && (*(Callback *)&object->callbackAC) && object->keyframeCount &&
      WIDGET_MOTION(object)->time <= 0)
    (receiver->*(*(Callback *)&object->callbackAC))(object);
}
