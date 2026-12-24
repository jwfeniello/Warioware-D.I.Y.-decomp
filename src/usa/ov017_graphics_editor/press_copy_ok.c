typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#include "wwdiy/decls/main_game_systems.h"

/* The object screen's callback table: pairs of words, a pointer to member
 * function each. */
extern GraphicsCallback gObjectMenuCallbacks[];

#define CALLBACK_COMPLETE_COPY 101 /* CompleteObjectAnimationCopy */

/* Press handler of OK while a copy inside the object waits for its
 * destination (table entry 77): presses the button, restarts the scene's
 * timer and starts CompleteObjectAnimationCopy as the per-frame callback,
 * with the scene busy. */
void PressCopyOk(GraphicsObjectMenu *menu, GraphicsWidget *button) {
    ShowButtonStateAndPlaySound(menu, button, 0, 1, 0);
    menu->controlTimer = 0;
    {
        GraphicsCallback callback = gObjectMenuCallbacks[CALLBACK_COMPLETE_COPY];
        callback.thisAdjust -= 0x70;
        menu->updateCallback = callback;
    }
    menu->controlFlags |= GRAPHICS_SCENE_BUSY;
}
