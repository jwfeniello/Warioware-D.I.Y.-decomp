#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
/* The object screen's callback table and the empty callback. */
extern MemberCallbackRecord target_02205524[], gNoCallback;
void ShowButtonStateAndPlaySound(GraphicsObjectMenu *, GraphicsWidget *, int, int, int),
    PlayMotionWithCallback(void *, int, MemberCallbackRecord),
    MoveDisplayObjectTo(GraphicsWidgetList *, int, int, int, int),
    StartMotionDelay(void *, int), SetAnimationActive(GraphicsWidget *, int),
    StopSoundPlayer(GraphicsSound *, int);
}

#define CALLBACK_OPEN_FRAME_COPY_GRID 54 /* OpenFrameCopyGrid */

/* Press handler of back on the frame resize screen (table entry 56):
 * presses the button, clears controlC84's callback, starts the scene's
 * control animation with OpenFrameCopyGrid at its end, stops the resize
 * cursor's per-frame callback and its drag sound. */
extern "C" void PressResizeBack(GraphicsObjectMenu *menu,
                                                                  GraphicsWidget *button) {
  ShowButtonStateAndPlaySound(menu, button, 0, 1, 0);
  PlayMotionWithCallback(menu->controlC84, 0, gNoCallback);
  menu->controlFlags |= GRAPHICS_SCENE_BUSY;
  StartMotionDelay(&menu->vtable38, 8);
  {
    MemberCallbackRecord p = {target_02205524[CALLBACK_OPEN_FRAME_COPY_GRID].functionAddress,
                              target_02205524[CALLBACK_OPEN_FRAME_COPY_GRID].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&menu->animationEndCallback = p;
  }
  *(MemberCallbackRecord *)&menu->resizeWidgets[RESIZE_CURSOR].updateCallback = gNoCallback;
  StopSoundPlayer(&menu->dragSound, 0);
}
