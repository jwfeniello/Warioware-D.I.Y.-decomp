/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplyCanvasSelectionButton ov017_021e9994_usa_m2c_sweep_sp2p4_byte
#define ActivateGraphicsSelectionButton ov017_021e9a34_usa_m2c_sweep_sp2p4_byte
#define RestoreGraphicsSelectionButton ov017_021e9ab0_usa_m2c_sweep_sp2p4_byte
#define StartWidgetMotionAnimated target_0200f954
#define ActivateButtonAndPlaySound target_02037bd4
#define ApplyGraphicsSelection target_021f1dd4
#define RestoreGraphicsSelectionLayers target_021f1f6c
#define PlaySoundOnce target_02005bbc
#define ClearGraphicsSelection target_021f1ba0
#define CommitCanvasRectFill target_021f1d0c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/graphics_editor.h"

void PlaySoundOnce(GraphicsSound *, s32); /* plays a sound unless one is playing */
void StartWidgetMotionAnimated(GraphicsWidget *);
void ActivateButtonAndPlaySound(GraphicsEditor *, s32, u32, s32, s32);
void ClearGraphicsSelection(GraphicsEditor *);
void CommitCanvasRectFill(GraphicsEditor *);
void ApplyGraphicsSelection(GraphicsEditor *);
void RestoreGraphicsSelectionLayers(GraphicsEditor *);

/* The three selection buttons (main buttons 8-10). Each presses its button,
 * does its action, starts the button's motion and deactivates it, then
 * activates main button 3 while a piece is edited (subEdit) or button 1
 * otherwise. */

/* Button 8: marks the canvas changed, commits a pending rectangle fill and
 * applies the selection rectangle; plays tool sound 0xA1. */
void ApplyCanvasSelectionButton(GraphicsEditor *editor, s32 button) {
    s32 index;

    ActivateButtonAndPlaySound(editor, button, 0U, 1, 0);
    editor->canvasChanged = 1;
    CommitCanvasRectFill(editor);
    ClearGraphicsSelection(editor);
    StartWidgetMotionAnimated(&editor->buttons[8]);
    editor->buttons[8].active = 0;
    if (editor->subEdit != 0) {
        index = 3;
    } else {
        index = 1;
    }
    GRAPHICS_SET_ACTIVE(&editor->buttons[index], 1); /* a bitfield store compiles differently here */
    PlaySoundOnce(&editor->toolSound, 0xA1);
}

/* Button 9: applies the selection (ApplyGraphicsSelection). */
void ActivateGraphicsSelectionButton(GraphicsEditor *editor, s32 button) {
    s32 index;

    ActivateButtonAndPlaySound(editor, button, 0U, 1, 0);
    ApplyGraphicsSelection(editor);
    StartWidgetMotionAnimated(&editor->buttons[9]);
    editor->buttons[9].active = 0;
    if (editor->subEdit != 0) {
        index = 3;
    } else {
        index = 1;
    }
    GRAPHICS_SET_ACTIVE(&editor->buttons[index], 1); /* a bitfield store compiles differently here */
}

/* Button 10: restores the layers under the selection
 * (RestoreGraphicsSelectionLayers). */
void RestoreGraphicsSelectionButton(GraphicsEditor *editor, s32 button) {
    s32 index;

    ActivateButtonAndPlaySound(editor, button, 0U, 1, 0);
    RestoreGraphicsSelectionLayers(editor);
    StartWidgetMotionAnimated(&editor->buttons[10]);
    editor->buttons[10].active = 0;
    if (editor->subEdit != 0) {
        index = 3;
    } else {
        index = 1;
    }
    GRAPHICS_SET_ACTIVE(&editor->buttons[index], 1); /* a bitfield store compiles differently here */
}
