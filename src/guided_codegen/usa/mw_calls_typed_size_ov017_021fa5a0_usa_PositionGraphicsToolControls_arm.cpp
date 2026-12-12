/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressFrameCopyGridBack ov017_021fa5a0_usa_PositionGraphicsToolControls
#define gNoCallback target_020bfc00
#define SetAnimationCallback target_0200ee5c
#define ActivateButtonAndPlaySound target_02037bd4
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define RestartControlAnimation target_0200f274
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

#define CALLBACK_OPEN_SOURCE_SELECTOR 1 /* OpenAnimationSourceSelector */

/* Press handler of back in the frame copy grid (table entry 64): presses
 * the button, clears the callbacks of controlC84, the frame panel and
 * costList, slides the tile counter to x 72 and starts the scene's
 * control animation with OpenAnimationSourceSelector at its end. */
extern "C" void PressFrameCopyGridBack(GraphicsObjectMenu *menu,
                                                                GraphicsWidget *button) {
  ActivateButtonAndPlaySound(menu, button, 0, 1, 0);
  SetAnimationCallback(menu->controlC84, 0, gNoCallback);
  SetAnimationCallback(&menu->framePanel, 0, gNoCallback);
  SetAnimationCallback(&menu->costList, 0, gNoCallback);
  MoveWidgetToAbsolutePositionAlt(&menu->digitList, 72, 0, 8, 4);
  menu->controlFlags |= GRAPHICS_SCENE_BUSY;
  RestartControlAnimation(&menu->vtable38, 8);
  {
    MemberCallbackRecord p = {target_02205524[CALLBACK_OPEN_SOURCE_SELECTOR].functionAddress,
                              target_02205524[CALLBACK_OPEN_SOURCE_SELECTOR].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&menu->animationEndCallback = p;
  }
}
