/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OnRadioButtonPressed main_02011e74_usa_selection_callback
#define __dynamic_cast target_020b6384
#define GetDisplayChild target_0201168c
#define SelectRadioButton target_02011cc8
#define gTypeInfoCDisplayObject target_020c0544
#define typeinfo_CDisplayButton target_020c0594
/* NAMES END */
#include "wwdiy/display.h"
struct Receiver {};
typedef void (Receiver::*Callback)(void *);

/* RTTI of CDisplayObject and CDisplayButton (__dynamic_cast arguments). */
#define gDisplayObjectTypeInfo gTypeInfoCDisplayObject
#define gDisplayButtonTypeInfo typeinfo_CDisplayButton
extern "C" unsigned char gDisplayObjectTypeInfo[], gDisplayButtonTypeInfo[];
extern "C" void *__dynamic_cast(void *object, void *fromType, void *toType, int flags);
extern "C" void *GetDisplayChild(void *group, unsigned index);
extern "C" void SelectRadioButton(void *group, short index);

#define BUTTON(object) __dynamic_cast(object, gDisplayObjectTypeInfo, gDisplayButtonTypeInfo, -1)

/* The press handler of a radio group's buttons (DisplayRadioHandler 1, 2
 * and 5), run on the group with the pressed button. Unless the group needs
 * a press of its own and has none, it selects the button's index (0 when
 * it is not found) and, when that changed the selection, calls the
 * group's onChange. */
extern "C" void OnRadioButtonPressed(DisplayRadioGroup *group, void *pressed) {
  if (pressed)
    pressed = BUTTON(pressed);
  if (group->needsPress && !group->pressed)
    return;
  short index = 0;
  for (unsigned i = 0; i < group->children.size; ++i) {
    void *button = GetDisplayChild(group, i);
    if (button)
      button = BUTTON(button);
    if (button == pressed) {
      index = (short)i;
      break;
    }
  }
  if (group->selected == index)
    return;
  SelectRadioButton(group, index);
  if (group->selected != group->previous && *(Callback *)&group->onChange && group->handlerReceiver)
    (((Receiver *)group->handlerReceiver)->*(*(Callback *)&group->onChange))(group);
}
