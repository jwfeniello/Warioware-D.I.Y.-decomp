/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateCanvasZoom ov017_021f15a0_usa_Function
#define MathOp208f764ThenConvert target_0208f6e8
#define ClampInt_021f17f0 target_021f17f0
#define ClampCanvasScrollAndUpdateArrows target_021f180c
#define DrawSelectionFrame target_021f2d0c
#define DrawGraphicsEditorBrushPanel_021f33b0 target_021f33b0
#define gScreens target_020c94f4
/* NAMES END */
typedef unsigned char u8;
typedef signed short s16;
typedef int s32;
typedef long long s64;
#include "wwdiy/graphics_editor.h"

extern "C" {
void ClampCanvasScrollAndUpdateArrows(GraphicsEditor *editor);
s32 MathOp208f764ThenConvert(s32 v);
void ClampInt_021f17f0(s32 *value, s32 low, s32 high);
void DrawSelectionFrame(GraphicsEditor *editor);
void DrawGraphicsEditorBrushPanel_021f33b0(GraphicsEditor *editor);

extern u8 gScreens[]; /* screen settings (ScreenSettings in wwdiy/microgame_play.h) */
}

/* Words of the main screen's settings, probably the BG3 affine transform:
 * 0x94-0xA0 the 2x2 matrix, 0xAC/0xB0 the offset (4.12 fixed point). */
#define SCREEN_WORD(off) (*(s32 *)(gScreens + (off)))
#define SCREEN_MATRIX_A 0x94
#define SCREEN_MATRIX_B 0x98
#define SCREEN_MATRIX_C 0x9C
#define SCREEN_MATRIX_D 0xA0
#define SCREEN_OFFSET_X 0xAC
#define SCREEN_OFFSET_Y 0xB0

#pragma always_inline on
static inline s32 FX_Mul(s32 a, s32 b) { return (s32)(((s64)a * b + 0x800) >> 12); }
#define FX_MUL(a, b) FX_Mul(a, b)

/* Per-frame update of the canvas view: clamps the scroll, moves zoomScale
 * one zoomStep towards zoom << 12 and writes the screen transform from it
 * (MathOp208f764ThenConvert is probably the reciprocal) and from the scroll
 * position, clamped so that the image stays in view. While the zoom moves
 * it redraws the selection frame; when it arrives, restores the brush
 * panel and sets the canvas touch area to the shown image size (at most
 * viewMaxWidth x viewMaxHeight). */
extern "C" void UpdateCanvasZoom(GraphicsEditor *editor)
{
    s32 scroll[2]; /* [1] x, [0] y in 4.12 fixed point */
    int changed;
    s32 shownZoom, scale, margin; /* scale: probably 1 / zoom; shownZoom: 1 / scale */

    ClampCanvasScrollAndUpdateArrows(editor);
    changed = 0;
    scroll[1] = editor->scrollX << 12;
    scroll[0] = editor->scrollY << 12;
    if (editor->zoomScale != (editor->zoom << 12)) {
        changed = 1;
        editor->zoomScale = editor->zoomScale + editor->zoomStep;
    }
    scale = MathOp208f764ThenConvert(editor->zoomScale) & ~0xf;
    SCREEN_WORD(SCREEN_MATRIX_A) = scale;
    SCREEN_WORD(SCREEN_MATRIX_B) = 0;
    SCREEN_WORD(SCREEN_MATRIX_C) = 0;
    SCREEN_WORD(SCREEN_MATRIX_D) = scale;
    shownZoom = MathOp208f764ThenConvert(scale);
    if (editor->zoomScale < (editor->fitZoom << 12))
        scale = MathOp208f764ThenConvert(editor->fitZoom << 12) & ~0xf;

    margin = FX_MUL(((editor->fitZoom * editor->canvasWidth) / 2) << 12, scale);
    ClampInt_021f17f0(&scroll[1], margin, (editor->canvasWidth << 12) - margin);
    margin = FX_MUL(((editor->fitZoom * editor->canvasHeight) / 2) << 12, scale);
    ClampInt_021f17f0(&scroll[0], margin, (editor->canvasHeight << 12) - margin);

    SCREEN_WORD(SCREEN_OFFSET_X) = (FX_MUL(scroll[1] - ((editor->canvasWidth / 2) << 12), shownZoom)
                                    - (0x80 - editor->viewX) * (shownZoom - 0x1000)) / 4096;
    SCREEN_WORD(SCREEN_OFFSET_Y) = (FX_MUL(scroll[0] - ((editor->canvasHeight / 2) << 12), shownZoom)
                                    - (0x60 - editor->viewY) * (shownZoom - 0x1000)) / 4096;

    if (changed) {
        DrawSelectionFrame(editor);
        if (editor->zoomScale == (editor->zoom << 12)) {
            s32 width, height;
            editor->brushPanelShown = editor->brushPanelSetting;
            DrawGraphicsEditorBrushPanel_021f33b0(editor);
            width = editor->zoom * editor->imageWidth;
            height = editor->zoom * editor->imageHeight;
            if (width > editor->viewMaxWidth)
                width = editor->viewMaxWidth;
            if (height > editor->viewMaxHeight)
                height = editor->viewMaxHeight;
            editor->canvasControl.halfWidth = width / 2;
            editor->canvasControl.halfHeight = height / 2;
        }
    }
}
