typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#include "wwdiy/decls/main_lib_c_runtime.h"
#include "wwdiy/decls/ov017_graphics_editor.h"

void PlaySoundOnce(GraphicsSound *, s32);
void ShowButtonStateAndPlaySound(GraphicsEditor *, GraphicsWidget *, u8, s32, s32);

/* Press handler of a canvas scroll button (X -1, left): while the
 * button is held, sets scrollDirX, turns the canvas touch off, animates
 * the button, starts the scroll sound (0xA7) unless it plays, and clamps
 * targetScrollX so the shown part stays on the canvas: half of the
 * canvas margin plus the shown width in canvas pixels
 * (viewMaxWidth / zoomScale) on each side. */
void StartCanvasScrollXNegative(GraphicsEditor *editor, GraphicsWidget *button) {
    s32 half;
    s32 canvasWidth;
    u32 span;

    if (button->held == 0) {
        return;
    }
    editor->scrollDirX = -1;
    editor->canvasTouchEnabled = 0;
    ShowButtonStateAndPlaySound(editor, button, 0, 1, 0);
    PlaySoundOnce(&editor->canvasScrollSound, 0xA7);
    canvasWidth = editor->canvasWidth;
    span = (canvasWidth - editor->imageWidth) + _s32_div_f(editor->viewMaxWidth << 12, editor->zoomScale);
    half = (s32) span / 2;
    ClampInt_021e4664(&editor->targetScrollX, half, canvasWidth - half);
}
