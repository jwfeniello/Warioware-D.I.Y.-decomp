#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_system.h"

extern "C" {
/* The object screen's callback table and the empty callback. */
extern MemberCallbackRecord gObjectMenuCallbacks[], gNoCallback;
void PlayMotionWithCallback(void *, int, MemberCallbackRecord);
}

#define CALLBACK_OPEN_COPY_PROMPT 55 /* OpenObjectFrameCopyPrompt */

/* Press handler of OK on the frame resize screen (table entry 57):
 * presses the button, slides the tile counter to x 72, clears
 * controlC84's callback, turns off the back button, starts the scene's
 * control animation with OpenObjectFrameCopyPrompt at its end, stops the
 * resize cursor's per-frame callback and its drag sound. */
extern "C" void PressResizeOk(GraphicsObjectMenu *menu,
                                                             GraphicsWidget *button) {
  ShowButtonStateAndPlaySound(menu, button, 0, 1, 0);
  MoveDisplayObjectTo(&menu->digitList, 72, 0, 8, 4);
  PlayMotionWithCallback(menu->controlC84, 0, gNoCallback);
  SetMotionReverse(&menu->menuButtons[MENU_BUTTON_BACK], 0);
  menu->controlFlags |= GRAPHICS_SCENE_BUSY;
  StartMotionDelay(&menu->vtable38, 8);
  {
    MemberCallbackRecord p = {gObjectMenuCallbacks[CALLBACK_OPEN_COPY_PROMPT].functionAddress,
                              gObjectMenuCallbacks[CALLBACK_OPEN_COPY_PROMPT].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&menu->animationEndCallback = p;
  }
  *(MemberCallbackRecord *)&menu->resizeWidgets[RESIZE_CURSOR].updateCallback = gNoCallback;
  StopSoundPlayer(&menu->dragSound, 0);
}
