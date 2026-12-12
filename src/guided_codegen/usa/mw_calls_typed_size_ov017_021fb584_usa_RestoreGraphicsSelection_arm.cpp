/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressCopyCancel ov017_021fb584_usa_RestoreGraphicsSelection
#define gNoCallback target_020bfc00
#define SetAnimationCallback target_0200ee5c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define gGraphicsMenuAnimation target_021a2ba0
#define ActivateButtonAndPlaySound target_02037bd4
#define RestartControlAnimation target_0200f274
#define SetAnimationActive target_0200ee2c
#define UpdateObjectMenuButtons target_021fe5a8
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern int gGraphicsMenuAnimation; /* animation chosen on the object screen */
/* The object screen's callback table and the empty callback. */
extern MemberCallbackRecord target_02205524[], gNoCallback;
void ActivateButtonAndPlaySound(GraphicsObjectMenu *, GraphicsWidget *, int, int, int),
    SetAnimationCallback(void *, int, MemberCallbackRecord),
    MoveWidgetToAbsolutePositionAlt(GraphicsWidgetList *, int, int, int, int),
    RestartControlAnimation(void *, int), SetAnimationActive(GraphicsWidget *, int),
    UpdateObjectMenuButtons(GraphicsObjectMenu *);
}

#define CALLBACK_OPEN_OBJECT_SCREEN 99 /* OpenObjectFrameEditor */

/* Press handler of cancel while a copy inside the object waits for its
 * destination (table entry 76): presses the button, clears the callbacks
 * of controlC84, the frame panel and costList, slides the animation list
 * and the tile counter back to (0, 0), chooses the copy source again and
 * ends the copy (copySourceAnimation -1), refreshes the animation
 * controls, turns the cancel button back on and starts the scene's
 * control animation with OpenObjectFrameEditor at its end. */
extern "C" void PressCopyCancel(GraphicsObjectMenu *menu,
                                                            GraphicsWidget *button) {
  ActivateButtonAndPlaySound(menu, button, 0, 1, 0);
  SetAnimationCallback(menu->controlC84, 0, gNoCallback);
  MoveWidgetToAbsolutePositionAlt(&menu->animationList, 0, 0, 8, 4);
  SetAnimationCallback(&menu->framePanel, 0, gNoCallback);
  SetAnimationCallback(&menu->costList, 0, gNoCallback);
  MoveWidgetToAbsolutePositionAlt(&menu->digitList, 0, 0, 8, 4);
  menu->animation = gGraphicsMenuAnimation = menu->copySourceAnimation;
  menu->copySourceAnimation = -1;
  UpdateObjectMenuButtons(menu);
  SetAnimationActive(&menu->menuButtons[MENU_BUTTON_CANCEL], 1);
  menu->controlFlags |= GRAPHICS_SCENE_BUSY;
  RestartControlAnimation(&menu->vtable38, 8);
  {
    MemberCallbackRecord p = {target_02205524[CALLBACK_OPEN_OBJECT_SCREEN].functionAddress,
                              target_02205524[CALLBACK_OPEN_OBJECT_SCREEN].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&menu->animationEndCallback = p;
  }
}
