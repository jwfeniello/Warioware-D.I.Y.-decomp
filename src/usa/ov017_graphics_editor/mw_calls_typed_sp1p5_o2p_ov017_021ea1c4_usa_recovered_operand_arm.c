/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartCanvasScrollYNegative ov017_021ea1c4_usa_recovered_operand
#define _s32_div_f target_020b3f68
#define PlaySoundOnce target_02005bbc
#define ActivateButtonAndPlaySound target_02037bd4
#define ClampInt_021e4664 target_021e4664
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

s32 _s32_div_f(s32, s32);
void PlaySoundOnce(GraphicsSound *, s32);
void ActivateButtonAndPlaySound(GraphicsEditor *, GraphicsWidget *, u8, s32, s32);
void ClampInt_021e4664(s32 *, s32, s32);

/* Press handler of a canvas scroll button (Y -1, up): while the
 * button is held, sets scrollDirY, turns the canvas touch off, animates
 * the button, starts the scroll sound (0xA7) unless it plays, and clamps
 * targetScrollY so the shown part stays on the canvas: half of the
 * canvas margin plus the shown height in canvas pixels
 * (viewMaxHeight / zoomScale) on each side. */
void StartCanvasScrollYNegative(GraphicsEditor *editor, GraphicsWidget *button) {
    s32 half;
    s32 canvasHeight;
    u32 span;

    if (button->held == 0) {
        return;
    }
    editor->scrollDirY = -1;
    editor->canvasTouchEnabled = 0;
    ActivateButtonAndPlaySound(editor, button, 0, 1, 0);
    PlaySoundOnce(&editor->canvasScrollSound, 0xA7);
    canvasHeight = editor->canvasHeight;
    span = (canvasHeight - editor->imageHeight) + _s32_div_f(editor->viewMaxHeight << 12, editor->zoomScale);
    half = (s32) span / 2;
    ClampInt_021e4664(&editor->targetScrollY, half, canvasHeight - half);
}
