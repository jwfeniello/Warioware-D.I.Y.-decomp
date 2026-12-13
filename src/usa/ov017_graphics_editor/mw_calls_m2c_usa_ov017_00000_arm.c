/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallDestroySceneWidgetResources ov017_021e46b0_usa_m2c
#define ClampInt_021e4664 ov017_021e4664_usa_m2c
#define ShowPrompt_021e7c58 ov017_021e7c58_usa_m2c
#define ResetSpriteAt8F28 ov017_021e48ac_usa_m2c
#define SlideOutListE5A8 ov017_021e46d4_usa_m2c
#define SlideInListE5A8 ov017_021e46fc_usa_m2c
#define IsGraphicsEditTargetPart ov017_021e3080_usa_m2c
#define ClampS8_021e4680 ov017_021e4680_usa_m2c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetEntryAnimation target_02011960
#define DestroySceneWidgetResources target_02035ad4
#define ActivateButtonAndPlaySound target_02037bd4
#define gGraphicsEditTarget target_021a2c94
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef signed char s8;
#include "wwdiy/graphics_editor.h"

void MoveWidgetToAbsolutePositionAlt();
void SetEntryAnimation();
void DestroySceneWidgetResources();
void ActivateButtonAndPlaySound();
extern u32 gGraphicsEditTarget; /* enum GraphicsEditTarget */

void CallDestroySceneWidgetResources(void) {
    DestroySceneWidgetResources();
}

/* Clamps *value to [low, high]. */
void ClampInt_021e4664(s32 *value, s32 low, s32 high) {
    if (*value < low) {
        *value = low;
    }
    if (*value > high) {
        *value = high;
    }
}

/* Button press: activates the touched button and plays its sound. */
void ShowPrompt_021e7c58(GraphicsEditor *editor, GraphicsWidget *button) {
    ActivateButtonAndPlaySound(editor, button, 0, 1, 0);
}

/* Sets animation 0 on the first main control. */
void ResetSpriteAt8F28(GraphicsEditor *editor) {
    SetEntryAnimation(&editor->buttons[0], 0, 0);
}

/* Slides the panel at 0xE5A8 up by 32 pixels over 8 frames. */
void SlideOutListE5A8(GraphicsEditor *editor) {
    MoveWidgetToAbsolutePositionAlt(&editor->slidePanel, 0, -0x20, 8, 4);
}

/* Slides the same panel back to y 0. */
void SlideInListE5A8(GraphicsEditor *editor) {
    MoveWidgetToAbsolutePositionAlt(&editor->slidePanel, 0, 0, 8, 4);
}

/* Returns 1 for the edit targets 3-5, which edit a part of a background,
 * object or record slot with a size of their own. */
s32 IsGraphicsEditTargetPart(void) {
    if (gGraphicsEditTarget - GRAPHICS_EDIT_BACKGROUND_PART <= 2U) {
        return 1;
    }
    return 0;
}

/* Clamps the signed byte *value to [low, high]. */
void ClampS8_021e4680(s8 *value, s32 low, s32 high) {
    if (*value < low) {
        *value = (s8) low;
    }
    if (*value > high) {
        *value = (s8) high;
    }
}
