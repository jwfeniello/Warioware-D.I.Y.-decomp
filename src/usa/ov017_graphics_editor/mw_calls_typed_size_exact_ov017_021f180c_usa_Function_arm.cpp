/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClampCanvasScrollAndUpdateArrows ov017_021f180c_usa_Function
#define SetControlVisibility target_0200ea20
#define _s32_div_f target_020b3f68
#define ClampInt_021e4664 target_021e4664
/* NAMES END */
typedef unsigned char u8;
typedef int s32;
#include "wwdiy/graphics_editor.h"

extern "C" {
s32 _s32_div_f(s32 num, s32 den);
void ClampInt_021e4664(s32 *value, s32 low, s32 high);
void SetControlVisibility(GraphicsWidget *widget, int visible);
}

/* Moves the scroll position to targetScrollX/Y and clamps it so that the
 * view stays inside the image (minScroll to canvas size - minScroll, from
 * the shown size at zoomScale, at most viewMaxWidth x viewMaxHeight). Shows
 * each scroll arrow only while the image is larger than the view on its
 * axis and the scroll is not at that arrow's edge; stops a held canvas
 * scroll (scrollDirX/Y) at an edge. */
extern "C" void ClampCanvasScrollAndUpdateArrows(GraphicsEditor *editor)
{
    s32 shownWidth;
    s32 scrollsX;
    s32 shownHeight;
    s32 minScrollX;
    s32 scrollsY;
    s32 imageHeight;
    s32 minScrollY;
    s32 imageWidth;
    s32 canvasWidth;
    s32 scale;

    scrollsY = editor->viewMaxHeight < (editor->imageHeight * editor->zoomScale) / 4096;
    scrollsX = editor->viewMaxWidth < (editor->imageWidth * editor->zoomScale) / 4096;
    editor->scrollX = editor->targetScrollX;
    editor->scrollY = editor->targetScrollY;
    scale = editor->zoomScale;
    imageHeight = editor->imageHeight;
    imageWidth = editor->imageWidth;
    shownWidth = (imageWidth * scale) / 4096;
    shownHeight = (imageHeight * scale) / 4096;
    if (editor->viewMaxWidth < shownWidth)
        shownWidth = editor->viewMaxWidth;
    if (shownHeight > editor->viewMaxHeight)
        shownHeight = editor->viewMaxHeight;
    canvasWidth = editor->canvasWidth;
    minScrollX = (canvasWidth - imageWidth + _s32_div_f(shownWidth << 12, scale)) / 2;
    minScrollY = (editor->canvasHeight - imageHeight + _s32_div_f(shownHeight << 12, scale)) / 2;
    ClampInt_021e4664(&editor->scrollX, minScrollX, canvasWidth - minScrollX);
    ClampInt_021e4664(&editor->scrollY, minScrollY, editor->canvasHeight - minScrollY);

    if (scrollsY) {
        SetControlVisibility(&editor->buttons[BUTTON_SCROLL_UP], editor->scrollY != minScrollY);
        SetControlVisibility(&editor->buttons[BUTTON_SCROLL_DOWN], editor->scrollY != editor->canvasHeight - minScrollY);
        if (editor->scrollY == minScrollY || editor->scrollY == editor->canvasHeight - minScrollY)
            editor->scrollDirY = 0;
    } else {
        SetControlVisibility(&editor->buttons[BUTTON_SCROLL_UP], 0);
        SetControlVisibility(&editor->buttons[BUTTON_SCROLL_DOWN], 0);
        editor->scrollDirY = 0;
    }
    if (scrollsX) {
        SetControlVisibility(&editor->buttons[BUTTON_SCROLL_RIGHT], editor->scrollX != editor->canvasWidth - minScrollX);
        SetControlVisibility(&editor->buttons[BUTTON_SCROLL_LEFT], editor->scrollX != minScrollX);
        if (editor->scrollX == minScrollX || editor->scrollX == editor->canvasWidth - minScrollX)
            editor->scrollDirX = 0;
    } else {
        SetControlVisibility(&editor->buttons[BUTTON_SCROLL_RIGHT], 0);
        SetControlVisibility(&editor->buttons[BUTTON_SCROLL_LEFT], 0);
        editor->scrollDirX = 0;
    }
}
