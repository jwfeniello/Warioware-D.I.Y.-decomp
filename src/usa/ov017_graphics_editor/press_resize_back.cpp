#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_system.h"

extern "C" {
/* The object screen's callback table and the empty callback. */
extern MemberCallbackRecord gObjectMenuCallbacks[], gNoCallback;
void PlayMotionWithCallback(void *, int, MemberCallbackRecord),
    SetAnimationActive(GraphicsWidget *, int);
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
    MemberCallbackRecord p = {gObjectMenuCallbacks[CALLBACK_OPEN_FRAME_COPY_GRID].functionAddress,
                              gObjectMenuCallbacks[CALLBACK_OPEN_FRAME_COPY_GRID].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&menu->animationEndCallback = p;
  }
  *(MemberCallbackRecord *)&menu->resizeWidgets[RESIZE_CURSOR].updateCallback = gNoCallback;
  StopSoundPlayer(&menu->dragSound, 0);
}
