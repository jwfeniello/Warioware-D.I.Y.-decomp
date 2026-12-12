/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressEditAnimationButton ov017_021f9178_usa_ActivateSelectedGraphicsTool
#define gGraphicsMenuAnimation target_021a2ba0
#define gNoCallback target_020bfc00
#define SetAnimationCallback target_0200ee5c
#define gGraphicsMenuObject target_021a2c64
#define IsObjectAnimationEditLocked target_021ff7f0
#define ActivateButtonAndPlaySound target_02037bd4
#define ShowControlWithParams target_02012198
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern int gGraphicsMenuObject, gGraphicsMenuAnimation; /* object and animation chosen on the object screen */
/* The object screen's callback table and the empty callback. */
extern MemberCallbackRecord target_02205524[], gNoCallback;
/* Returns 1 when the animation may not be edited (edit lock 021a2c24). */
int IsObjectAnimationEditLocked(GraphicsObjectMenu *, int, int);
void ActivateButtonAndPlaySound(GraphicsObjectMenu *, GraphicsWidget *, int, int, int),
    SetAnimationCallback(GraphicsWidgetList *, int, MemberCallbackRecord),
    ShowControlWithParams(void *, int, int, int, int);
}

#define CALLBACK_ENTER_PAINT_SCREEN 82 /* EnterGraphicsSceneMode */

/* Press handler (table entry 105): makes the chosen animation the current
 * one, presses the button (its third argument is the animation's edit
 * lock), clears the frame panel and costList callbacks and starts the
 * fade control in mode 2 with EnterGraphicsSceneMode, which opens the
 * paint screen, at its end. */
extern "C" void PressEditAnimationButton(GraphicsObjectMenu *menu,
                                                                GraphicsWidget *button) {
  gGraphicsMenuAnimation = menu->animation;
  ActivateButtonAndPlaySound(menu, button,
                  IsObjectAnimationEditLocked(menu, gGraphicsMenuObject, gGraphicsMenuAnimation), 1,
                  0);
  SetAnimationCallback(&menu->framePanel, 0, gNoCallback);
  SetAnimationCallback(&menu->costList, 0, gNoCallback);
  ShowControlWithParams(menu->fadeControl, 2, 16, 1, 1);
  {
    MemberCallbackRecord p = {target_02205524[CALLBACK_ENTER_PAINT_SCREEN].functionAddress,
                              target_02205524[CALLBACK_ENTER_PAINT_SCREEN].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&menu->fadeCallback = p;
  }
}
