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

#define CALLBACK_OPEN_SOURCE_SELECTOR 1 /* OpenAnimationSourceSelector */

/* Press handler of back in the frame copy grid (table entry 64): presses
 * the button, clears the callbacks of controlC84, the frame panel and
 * costList, slides the tile counter to x 72 and starts the scene's
 * control animation with OpenAnimationSourceSelector at its end. */
extern "C" void PressFrameCopyGridBack(GraphicsObjectMenu *menu,
                                                                GraphicsWidget *button) {
  ShowButtonStateAndPlaySound(menu, button, 0, 1, 0);
  PlayMotionWithCallback(menu->controlC84, 0, gNoCallback);
  PlayMotionWithCallback(&menu->framePanel, 0, gNoCallback);
  PlayMotionWithCallback(&menu->costList, 0, gNoCallback);
  MoveDisplayObjectTo(&menu->digitList, 72, 0, 8, 4);
  menu->controlFlags |= GRAPHICS_SCENE_BUSY;
  StartMotionDelay(&menu->vtable38, 8);
  {
    MemberCallbackRecord p = {gObjectMenuCallbacks[CALLBACK_OPEN_SOURCE_SELECTOR].functionAddress,
                              gObjectMenuCallbacks[CALLBACK_OPEN_SOURCE_SELECTOR].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&menu->animationEndCallback = p;
  }
}
