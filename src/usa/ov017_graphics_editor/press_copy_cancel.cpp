#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_graphics.h"

extern "C" {
/* The object screen's callback table and the empty callback. */
extern MemberCallbackRecord gObjectMenuCallbacks[], gNoCallback;
void PlayMotionWithCallback(void *, int, MemberCallbackRecord),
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
  ShowButtonStateAndPlaySound(menu, button, 0, 1, 0);
  PlayMotionWithCallback(menu->controlC84, 0, gNoCallback);
  MoveDisplayObjectTo(&menu->animationList, 0, 0, 8, 4);
  PlayMotionWithCallback(&menu->framePanel, 0, gNoCallback);
  PlayMotionWithCallback(&menu->costList, 0, gNoCallback);
  MoveDisplayObjectTo(&menu->digitList, 0, 0, 8, 4);
  menu->animation = gGraphicsMenuAnimation = menu->copySourceAnimation;
  menu->copySourceAnimation = -1;
  UpdateObjectMenuButtons(menu);
  SetMotionReverse(&menu->menuButtons[MENU_BUTTON_CANCEL], 1);
  menu->controlFlags |= GRAPHICS_SCENE_BUSY;
  StartMotionDelay(&menu->vtable38, 8);
  {
    MemberCallbackRecord p = {gObjectMenuCallbacks[CALLBACK_OPEN_OBJECT_SCREEN].functionAddress,
                              gObjectMenuCallbacks[CALLBACK_OPEN_OBJECT_SCREEN].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&menu->animationEndCallback = p;
  }
}
