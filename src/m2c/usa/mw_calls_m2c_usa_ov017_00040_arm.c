/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetObjectAndRefreshPanelFlipH ov017_021e98f4_usa_m2c
#define ResetObjectAndRefreshPanel131c ov017_021e9944_usa_m2c
#define ActivateButtonAndPlaySound target_02037bd4
#define AnimatePromptTextFromTable target_02037cf8
#define CommitCanvasRectFill target_021f1d0c
#define FlipSelectionBufferHorizontally target_021f1474
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/graphics_editor.h"

void ActivateButtonAndPlaySound();
void AnimatePromptTextFromTable();
void target_021f131c();
void FlipSelectionBufferHorizontally();
void CommitCanvasRectFill();

/* Button press: marks the canvas changed, finishes a pending rectangle fill
 * and mirrors the selection horizontally. */
void ResetObjectAndRefreshPanelFlipH(GraphicsEditor *editor, s32 button) {
    ActivateButtonAndPlaySound(editor, button, 0U, 1, 0);
    AnimatePromptTextFromTable(editor, (void *) button, 0U, 0);
    editor->canvasChanged = 1;
    CommitCanvasRectFill(editor);
    FlipSelectionBufferHorizontally(editor);
}

/* The same, with the unmatched selection operation at 021f131c in place of
 * the horizontal flip. */
void ResetObjectAndRefreshPanel131c(GraphicsEditor *editor, s32 button) {
    ActivateButtonAndPlaySound(editor, button, 0U, 1, 0);
    AnimatePromptTextFromTable(editor, (void *) button, 0U, 0);
    editor->canvasChanged = 1;
    CommitCanvasRectFill(editor);
    target_021f131c(editor);
}
