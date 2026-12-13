/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InvokeWidgetCallback main_0200e814_usa_callback
/* NAMES END */
#include "wwdiy/display.h"
struct CallbackReceiver {};
typedef void (CallbackReceiver::*Callback)(void *);

/* Calls the object's `step` callback on its receiver, if both are set
 * (from UPDATE, every frame). */
extern "C" void InvokeWidgetCallback(DisplayObject *object) {
  CallbackReceiver *receiver = (CallbackReceiver *)object->receiver;
  if (receiver && (*(Callback *)&object->step))
    (receiver->*(*(Callback *)&object->step))(object);
}
