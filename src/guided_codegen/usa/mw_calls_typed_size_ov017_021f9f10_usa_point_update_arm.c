/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressSourceSelectorOk ov017_021f9f10_usa_point_update
#define gNoCallback target_020bfc00
#define SetAnimationActive target_0200ee2c
#define SetAnimationCallback target_0200ee5c
#define RestartControlAnimation target_0200f274
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

/* The object screen's callback table (pointers to member functions) and
 * the empty callback. */
extern GraphicsCallback gNoCallback;
extern GraphicsCallback target_02205524[];
void SetAnimationActive();
void SetAnimationCallback();
void RestartControlAnimation();
void ActivateButtonAndPlaySound();

#define CALLBACK_OPEN_FRAME_COPY_GRID 67 /* OpenFrameCopyGrid */

/* Press handler of the OK button in the animation source selector (table
 * entry 70): marks the scene busy, presses the button, clears
 * controlC84's callback, turns off the cancel button, clears the chosen
 * animation (-1) and starts the scene's control animation with
 * OpenFrameCopyGrid, where the source animation is chosen, at its end. */
void PressSourceSelectorOk(GraphicsObjectMenu *menu, GraphicsWidget *button) {
    menu->controlFlags |= GRAPHICS_SCENE_BUSY;
    ActivateButtonAndPlaySound(menu, button, 0, 1, 0);
    SetAnimationCallback(menu->controlC84, 0, gNoCallback);
    SetAnimationActive(&menu->menuButtons[MENU_BUTTON_CANCEL], 0);
    menu->animation = -1;
    RestartControlAnimation(&menu->vtable38, 8);
    {
        GraphicsCallback callback = target_02205524[CALLBACK_OPEN_FRAME_COPY_GRID];
        callback.thisAdjust = callback.thisAdjust - 0x70;
        menu->animationEndCallback = callback;
    }
}
