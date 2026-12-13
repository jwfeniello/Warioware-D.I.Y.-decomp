/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetRadioChangeHandler main_02011dbc_usa_SetWidgetHandler
/* NAMES END */
#include "wwdiy/display.h"
class Receiver;
typedef void (Receiver::*Callback)(void *);

/* Sets the radio group's change handler: `handler` runs on `owner` with
 * the group after a press selects another button. */
extern "C" void SetRadioChangeHandler(DisplayRadioGroup *group, Receiver *owner, Callback handler) {
  group->handlerReceiver = owner;
  *(Callback *)&group->onChange = handler;
}
