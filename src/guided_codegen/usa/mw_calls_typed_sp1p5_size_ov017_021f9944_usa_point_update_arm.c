/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressRenameAnimationButton ov017_021f9944_usa_point_update
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define RestartControlAnimation target_0200f274
#define ActivateButtonAndPlaySound target_02037bd4
#define gGraphicsMenuAnimation target_021a2ba0
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

/* The object screen's callback table: pairs of words, a pointer to member
 * function each. */
extern GraphicsCallback target_02205524[];
extern s32 MoveWidgetToAbsolutePositionAlt();
extern s32 RestartControlAnimation();
extern s32 ActivateButtonAndPlaySound();
extern s32 gGraphicsMenuAnimation; /* animation chosen on the object screen */

#define CALLBACK_OPEN_ANIMATION_NAME 71 /* RestoreGraphicsSelectionPanel */

/* Press handler (table entry 23), probably the rename animation button:
 * makes the chosen animation the current one, presses the button, turns
 * off menu buttons 0, 1, 3, 4 and 9 and on OK and cancel, slides the tile
 * counter to x 72 and starts the scene's control animation with
 * RestoreGraphicsSelectionPanel, which opens the name editor on the
 * animation name, at its end. */
void PressRenameAnimationButton(GraphicsObjectMenu *menu, GraphicsWidget *button) {
    gGraphicsMenuAnimation = menu->animation;
    ActivateButtonAndPlaySound(menu, button, 0, 1, 0);
    menu->menuButtons[0].active = 0;
    menu->menuButtons[1].active = 0;
    menu->menuButtons[3].active = 0;
    menu->menuButtons[4].active = 0;
    menu->menuButtons[MENU_BUTTON_OK].active = 1;
    menu->menuButtons[MENU_BUTTON_CANCEL].active = 1;
    menu->menuButtons[MENU_BUTTON_BACK].active = 0;
    MoveWidgetToAbsolutePositionAlt(&menu->digitList, 72, 0, 8, 4);
    menu->controlFlags |= GRAPHICS_SCENE_BUSY;
    RestartControlAnimation(&menu->vtable38, 8);
    {
        GraphicsCallback callback = target_02205524[CALLBACK_OPEN_ANIMATION_NAME];
        callback.thisAdjust -= 0x70;
        menu->animationEndCallback = callback;
    }
}
