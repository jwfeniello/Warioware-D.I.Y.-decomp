typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/graphics_editor.h"

void ShowButtonStateAndPlaySound();
void ShowTimedButtonHint();
void RotateSelectionBuffer();
void FlipSelectionBufferHorizontally();
void CommitCanvasRectFill();

/* Button press: marks the canvas changed, finishes a pending rectangle fill
 * and mirrors the selection horizontally. */
void PressFlipHorizontalButton(GraphicsEditor *editor, s32 button) {
    ShowButtonStateAndPlaySound(editor, button, 0U, 1, 0);
    ShowTimedButtonHint(editor, (void *) button, 0U, 0);
    editor->canvasChanged = 1;
    CommitCanvasRectFill(editor);
    FlipSelectionBufferHorizontally(editor);
}

/* The same, with the unmatched selection operation at 021f131c in place of
 * the horizontal flip. */
void ResetObjectAndRefreshPanel131c(GraphicsEditor *editor, s32 button) {
    ShowButtonStateAndPlaySound(editor, button, 0U, 1, 0);
    ShowTimedButtonHint(editor, (void *) button, 0U, 0);
    editor->canvasChanged = 1;
    CommitCanvasRectFill(editor);
    RotateSelectionBuffer(editor);
}
