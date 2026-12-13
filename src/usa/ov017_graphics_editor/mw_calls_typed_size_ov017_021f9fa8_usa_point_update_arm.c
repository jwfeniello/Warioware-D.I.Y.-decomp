/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressSourceSelectorCancel ov017_021f9fa8_usa_point_update
#define gNoCallback target_020bfc00
#define PlayMotionWithCallback target_0200ee5c
#define StartDisplayFade target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

/* The object screen's callback table (pointers to member functions) and
 * the empty callback. */
extern GraphicsCallback gNoCallback;
extern GraphicsCallback target_02205524[];
void PlayMotionWithCallback();
void StartDisplayFade();
void ActivateButtonAndPlaySound();

#define CALLBACK_BACK_TO_OBJECT_SCREEN 66 /* ResetObjectFrameEditor */

/* Press handler of the cancel button in the animation source selector
 * (table entry 51): marks the scene busy, presses the button, clears
 * sourceNameList's callback and starts the fade control in mode 2 with
 * ResetObjectFrameEditor, which goes back to the object screen, at its
 * end. */
void PressSourceSelectorCancel(GraphicsObjectMenu *menu, GraphicsWidget *button) {
    menu->controlFlags |= GRAPHICS_SCENE_BUSY;
    ActivateButtonAndPlaySound(menu, button, 0, 1, 0);
    PlayMotionWithCallback(&menu->sourceNameList, 0, gNoCallback);
    StartDisplayFade(menu->fadeControl, 2, 16, 1, 1);
    {
        GraphicsCallback callback = target_02205524[CALLBACK_BACK_TO_OBJECT_SCREEN];
        callback.thisAdjust = callback.thisAdjust - 0x70;
        menu->fadeCallback = callback;
    }
}
