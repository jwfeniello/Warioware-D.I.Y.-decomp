/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AddRadioButton main_02011c68_usa_AttachWidgetWithCallbacks
#define AddDisplayChild target_02010eb0
/* NAMES END */
#include "wwdiy/display.h"
class Receiver;
typedef void (Receiver::*Callback)(void *);
/* The radio callback table (enum DisplayRadioHandler). */
#define gRadioButtonHandlers target_020c050c
extern "C" {
extern Callback gRadioButtonHandlers[];
void AddDisplayChild(DisplayRadioGroup *group, DisplayObject *button);
}

#define CALLBACK(field) (*(Callback *)&(field))

/* Adds `button` to a radio group: its callbacks run on the group, and the
 * ones picked by the flags (press, callback84, callback64) select it
 * (SelectNodeEntryByCast). */
extern "C" void AddRadioButton(DisplayRadioGroup *group, DisplayObject *button,
                                          unsigned char selectOnPress,
                                          unsigned char selectOn84,
                                          unsigned char selectOn64) {
  button->receiver = group;
  if (selectOnPress)
    CALLBACK(button->press) = gRadioButtonHandlers[DISPLAY_RADIO_SELECT_PRESS];
  if (selectOn84)
    CALLBACK(button->callback84) = gRadioButtonHandlers[DISPLAY_RADIO_SELECT_84];
  if (selectOn64)
    CALLBACK(button->callback64) = gRadioButtonHandlers[DISPLAY_RADIO_SELECT_64];
  AddDisplayChild(group, button);
}
