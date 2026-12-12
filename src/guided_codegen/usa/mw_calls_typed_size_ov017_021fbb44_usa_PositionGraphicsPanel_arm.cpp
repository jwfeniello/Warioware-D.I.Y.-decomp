/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CancelAnimationName ov017_021fbb44_usa_PositionGraphicsPanel
#define gNoCallback target_020bfc00
#define RestartControlAnimation target_0200f274
#define SetAnimationActive target_0200ee2c
#define SetAnimationCallback target_0200ee5c
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
/* The object screen's callback table and the empty callback. */
extern MemberCallbackRecord target_02205524[], gNoCallback;
void RestartControlAnimation(void *, int), SetAnimationActive(GraphicsWidget *, int),
    SetAnimationCallback(void *, int, MemberCallbackRecord);
}

#define CALLBACK_CLOSE_NAME_EDITOR 42 /* OpenObjectAnimationSelector_021fbcb0 */

/* Cancel callback of the animation name editor (table entry 44): closes
 * the editor, whose animation ends in OpenObjectAnimationSelector_021fbcb0,
 * turns off its buttons[0] and clears controlC84's callback. */
extern "C" void CancelAnimationName(GraphicsObjectMenu *menu) {
  RestartControlAnimation(&menu->nameEditor, 8);
  {
    MemberCallbackRecord p = {target_02205524[CALLBACK_CLOSE_NAME_EDITOR].functionAddress,
                              target_02205524[CALLBACK_CLOSE_NAME_EDITOR].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&menu->nameEditor.callback = p;
  }
  SetAnimationActive(&menu->nameEditor.buttons[0], 0);
  SetAnimationCallback(menu->controlC84, 0, gNoCallback);
}
