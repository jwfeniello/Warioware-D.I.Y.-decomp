typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

/* The object screen's callback table (pointers to member functions) and
 * the empty callback. */
extern GraphicsCallback gNoCallback;
extern GraphicsCallback gObjectMenuCallbacks[];
void PlayMotionWithCallback();
void StartDisplayFade();
void ShowButtonStateAndPlaySound();

#define CALLBACK_BACK_TO_OBJECT_SCREEN 66 /* ResetObjectFrameEditor */

/* Press handler of the cancel button in the animation source selector
 * (table entry 51): marks the scene busy, presses the button, clears
 * sourceNameList's callback and starts the fade control in mode 2 with
 * ResetObjectFrameEditor, which goes back to the object screen, at its
 * end. */
void PressSourceSelectorCancel(GraphicsObjectMenu *menu, GraphicsWidget *button) {
    menu->controlFlags |= GRAPHICS_SCENE_BUSY;
    ShowButtonStateAndPlaySound(menu, button, 0, 1, 0);
    PlayMotionWithCallback(&menu->sourceNameList, 0, gNoCallback);
    StartDisplayFade(menu->fadeControl, 2, 16, 1, 1);
    {
        GraphicsCallback callback = gObjectMenuCallbacks[CALLBACK_BACK_TO_OBJECT_SCREEN];
        callback.thisAdjust = callback.thisAdjust - 0x70;
        menu->fadeCallback = callback;
    }
}
