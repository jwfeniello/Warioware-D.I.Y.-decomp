/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructRadioButtonContainer main_02011bc0_usa_InitCallbackWidget
#define gNoCallback target_020bfc00
#define ConstructDisplayContainer target_0200fe84
#define vtable_CRadioButtonContainer target_020c0808
/* NAMES END */
#include "wwdiy/display.h"
class Receiver;
typedef void (Receiver::*Callback)(void *);
/* The radio callback table (enum DisplayRadioHandler) and its vtable. */
#define gRadioButtonHandlers target_020c050c
#define gRadioGroupVtable vtable_CRadioButtonContainer
extern "C" {
extern Callback gRadioButtonHandlers[], gNoCallback;
extern const DisplayMethods gRadioGroupVtable[];
void ConstructDisplayContainer(DisplayRadioGroup *group);
}

#define CALLBACK(field) (*(Callback *)&(field))

/* CRadioButtonContainer's constructor: a container with nothing selected
 * and no change handler, whose callbacks run on itself: press sets
 * `pressed`, release and leave clear it. DISPLAY_PASS_TOUCH lets its
 * buttons take the touch as well. The empty callback is copied through a
 * local as the retail code does. */
extern "C" DisplayRadioGroup *ConstructRadioButtonContainer(DisplayRadioGroup *group) {
  ConstructDisplayContainer(group);
  group->object.methods = gRadioGroupVtable;
  group->selected = 0;
  group->previous = 0;
  group->needsPress = 0;
  group->pressed = 0;
  struct CallbackWords { int words[2]; };
  CallbackWords none;
  none.words[0] = ((CallbackWords *)&gNoCallback)->words[0];
  none.words[1] = ((CallbackWords *)&gNoCallback)->words[1];
  group->handlerReceiver = 0;
  *(CallbackWords *)&group->onChange = none;
  group->object.receiver = group;
  CALLBACK(group->object.press) = gRadioButtonHandlers[DISPLAY_RADIO_PRESS];
  CALLBACK(group->object.leave) = gRadioButtonHandlers[DISPLAY_RADIO_RELEASE_LEAVE];
  CALLBACK(group->object.release) = gRadioButtonHandlers[DISPLAY_RADIO_RELEASE];
  *(unsigned char *)&group->object.flags |= DISPLAY_PASS_TOUCH;
  return group;
}
