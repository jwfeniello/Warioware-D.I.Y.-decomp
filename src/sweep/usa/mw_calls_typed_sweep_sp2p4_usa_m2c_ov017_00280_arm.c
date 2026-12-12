/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetScrollValueBottom_021fb984 ov017_021fb984_usa_m2c_sweep_sp2p4_byte
#define OpenFrameEditorObjectSelector_021fbbbc ov017_021fbbbc_usa_m2c_sweep_sp2p4_byte
#define OpenObjectAnimationSelector_021fbcb0 ov017_021fbcb0_usa_m2c_sweep_sp2p4_byte
#define gGraphicsMenuObject target_021a2c64
#define ResetAnimationIfActive target_0200e460
#define SetAnimationActive target_0200ee2c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetModeIfChanged target_020176c4
#define PopulateObjectAnimationSelector target_021fd148
#define RenderResizedAnimationFrames target_021fdd2c
#define SetUpAnimationPlayer target_021ff4e0
#define gMessageBank target_021a2760
#define gSaveManagerHigh target_021cad24
#define gGraphicsMenuAnimation target_021a2ba0
#define GetMessageString target_0200c3cc
#define GetObjectSize target_02030fec
#define SetSpriteAnimationIndex target_0200aa2c
#define DrawAnimationNameLabel target_021fe188
#define SetFrameEditorPanelCallback target_021ff044
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

void SetSpriteAnimationIndex(void *, s16);
void ResetAnimationIfActive(GraphicsWidget *);
void SetAnimationActive(GraphicsWidget *, s32);
void MoveWidgetToAbsolutePositionAlt(GraphicsWidgetList *, s32, s32, s32, s32);
void SetModeIfChanged(void *, s32);
void PopulateObjectAnimationSelector(GraphicsObjectMenu *, s32, s32);
void RenderResizedAnimationFrames(GraphicsObjectMenu *, s32, s32, s32);
void DrawAnimationNameLabel(GraphicsObjectMenu *);
void SetFrameEditorPanelCallback(GraphicsObjectMenu *, s32, s32, s32);
void SetUpAnimationPlayer(GraphicsObjectMenu *, s32);
extern u8 gMessageBank[];
extern GraphicsAppState gSaveManagerHigh;
extern s32 gGraphicsMenuAnimation; /* animation chosen on the object screen */
extern s32 gGraphicsMenuObject; /* object chosen on the object screen */
s32 GetMessageString(u8 *, s32);
s32 GetObjectSize(u8 *, s32); /* object size 0-3 */

/* Stores `value` and shows it as the animation of the text editor's
 * buttons[1]. */
void SetScrollValueBottom_021fb984(GraphicsTextEditor *editor, s16 value) {
    editor->buttonIcon = value;
    SetSpriteAnimationIndex(editor->buttons[1].image, editor->buttonIcon);
}

/* Opens the animation selector for the chosen object: clears the busy
 * flag, deactivates menuButtons[5], fills the selector with the
 * object's animations, draws their frames at the object's size, shows the
 * object's name, places the frame panel, slides the digits back to (0, 0)
 * and sets help message 0x110000. */
void OpenFrameEditorObjectSelector_021fbbbc(GraphicsObjectMenu *menu) {
    s32 size;

    menu->controlFlags &= ~GRAPHICS_SCENE_BUSY;
    SetAnimationActive(&menu->menuButtons[5], 0);
    ResetAnimationIfActive(&menu->menuButtons[5]);
    PopulateObjectAnimationSelector(menu, gGraphicsMenuObject, gGraphicsMenuAnimation);
    size = GetObjectSize(gSaveManagerHigh.game, gGraphicsMenuObject);
    menu->selectorObject = gGraphicsMenuObject;
    RenderResizedAnimationFrames(menu, size, 0, 0);
    SetUpAnimationPlayer(menu, size);
    DrawAnimationNameLabel(menu);
    SetFrameEditorPanelCallback(menu, 0, 1, 1);
    MoveWidgetToAbsolutePositionAlt(&menu->digitList, 0, 0, 8, 4);
    SetModeIfChanged(menu->helpText, GetMessageString(gMessageBank, 0x110000));
}

/* OpenFrameEditorObjectSelector_021fbbbc without the busy flag, the object
 * name and the frame panel. */
void OpenObjectAnimationSelector_021fbcb0(GraphicsObjectMenu *menu) {
    s32 size;

    SetAnimationActive(&menu->menuButtons[5], 0);
    ResetAnimationIfActive(&menu->menuButtons[5]);
    PopulateObjectAnimationSelector(menu, gGraphicsMenuObject, gGraphicsMenuAnimation);
    size = GetObjectSize(gSaveManagerHigh.game, gGraphicsMenuObject);
    menu->selectorObject = gGraphicsMenuObject;
    RenderResizedAnimationFrames(menu, size, 0, 0);
    SetUpAnimationPlayer(menu, size);
    MoveWidgetToAbsolutePositionAlt(&menu->digitList, 0, 0, 8, 4);
    SetModeIfChanged(menu->helpText, GetMessageString(gMessageBank, 0x110000));
}
