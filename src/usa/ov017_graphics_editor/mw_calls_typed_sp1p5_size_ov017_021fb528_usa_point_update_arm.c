/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressCopyOk ov017_021fb528_usa_point_update
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

/* The object screen's callback table: pairs of words, a pointer to member
 * function each. */
extern GraphicsCallback target_02205524[];
extern s32 ActivateButtonAndPlaySound();

#define CALLBACK_COMPLETE_COPY 101 /* CompleteObjectAnimationCopy */

/* Press handler of OK while a copy inside the object waits for its
 * destination (table entry 77): presses the button, restarts the scene's
 * timer and starts CompleteObjectAnimationCopy as the per-frame callback,
 * with the scene busy. */
void PressCopyOk(GraphicsObjectMenu *menu, GraphicsWidget *button) {
    ActivateButtonAndPlaySound(menu, button, 0, 1, 0);
    menu->controlTimer = 0;
    {
        GraphicsCallback callback = target_02205524[CALLBACK_COMPLETE_COPY];
        callback.thisAdjust -= 0x70;
        menu->updateCallback = callback;
    }
    menu->controlFlags |= GRAPHICS_SCENE_BUSY;
}
