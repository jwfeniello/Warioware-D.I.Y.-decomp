typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

/* The object screen's callback table (pointers to member functions) and
 * the empty callback. */
extern GraphicsCallback gNoCallback;
extern GraphicsCallback gObjectMenuCallbacks[];
void SetMotionReverse();
void PlayMotionWithCallback();
void StartMotionDelay();
void ShowButtonStateAndPlaySound();

#define CALLBACK_OPEN_FRAME_COPY_GRID 67 /* OpenFrameCopyGrid */

/* Press handler of the OK button in the animation source selector (table
 * entry 70): marks the scene busy, presses the button, clears
 * controlC84's callback, turns off the cancel button, clears the chosen
 * animation (-1) and starts the scene's control animation with
 * OpenFrameCopyGrid, where the source animation is chosen, at its end. */
void PressSourceSelectorOk(GraphicsObjectMenu *menu, GraphicsWidget *button) {
    menu->controlFlags |= GRAPHICS_SCENE_BUSY;
    ShowButtonStateAndPlaySound(menu, button, 0, 1, 0);
    PlayMotionWithCallback(menu->controlC84, 0, gNoCallback);
    SetMotionReverse(&menu->menuButtons[MENU_BUTTON_CANCEL], 0);
    menu->animation = -1;
    StartMotionDelay(&menu->vtable38, 8);
    {
        GraphicsCallback callback = gObjectMenuCallbacks[CALLBACK_OPEN_FRAME_COPY_GRID];
        callback.thisAdjust = callback.thisAdjust - 0x70;
        menu->animationEndCallback = callback;
    }
}
