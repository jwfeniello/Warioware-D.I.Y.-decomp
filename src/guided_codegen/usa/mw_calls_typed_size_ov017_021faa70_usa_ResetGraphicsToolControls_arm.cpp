/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressResizeOk ov017_021faa70_usa_ResetGraphicsToolControls
#define gNoCallback target_020bfc00
#define ActivateButtonAndPlaySound target_02037bd4
#define SetAnimationCallback target_0200ee5c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define RestartControlAnimation target_0200f274
#define SetAnimationActive target_0200ee2c
#define StopSoundHandle_02005be0 target_02005be0
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
/* The object screen's callback table and the empty callback. */
extern MemberCallbackRecord target_02205524[], gNoCallback;
void ActivateButtonAndPlaySound(GraphicsObjectMenu *, GraphicsWidget *, int, int, int),
    SetAnimationCallback(void *, int, MemberCallbackRecord),
    MoveWidgetToAbsolutePositionAlt(GraphicsWidgetList *, int, int, int, int),
    RestartControlAnimation(void *, int), SetAnimationActive(GraphicsWidget *, int),
    StopSoundHandle_02005be0(GraphicsSound *, int);
}

#define CALLBACK_OPEN_COPY_PROMPT 55 /* OpenObjectFrameCopyPrompt */

/* Press handler of OK on the frame resize screen (table entry 57):
 * presses the button, slides the tile counter to x 72, clears
 * controlC84's callback, turns off the back button, starts the scene's
 * control animation with OpenObjectFrameCopyPrompt at its end, stops the
 * resize cursor's per-frame callback and its drag sound. */
extern "C" void PressResizeOk(GraphicsObjectMenu *menu,
                                                             GraphicsWidget *button) {
  ActivateButtonAndPlaySound(menu, button, 0, 1, 0);
  MoveWidgetToAbsolutePositionAlt(&menu->digitList, 72, 0, 8, 4);
  SetAnimationCallback(menu->controlC84, 0, gNoCallback);
  SetAnimationActive(&menu->menuButtons[MENU_BUTTON_BACK], 0);
  menu->controlFlags |= GRAPHICS_SCENE_BUSY;
  RestartControlAnimation(&menu->vtable38, 8);
  {
    MemberCallbackRecord p = {target_02205524[CALLBACK_OPEN_COPY_PROMPT].functionAddress,
                              target_02205524[CALLBACK_OPEN_COPY_PROMPT].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&menu->animationEndCallback = p;
  }
  *(MemberCallbackRecord *)&menu->resizeWidgets[RESIZE_CURSOR].updateCallback = gNoCallback;
  StopSoundHandle_02005be0(&menu->dragSound, 0);
}
