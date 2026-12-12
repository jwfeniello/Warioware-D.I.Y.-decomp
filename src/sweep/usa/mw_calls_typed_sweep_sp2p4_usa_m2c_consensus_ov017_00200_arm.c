/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsCanvasPixelDifferentFromColor ov017_021f50a8_usa_m2c_consensus_sweep_sp2p4_byte
#define gGraphicsEditColor target_021a2b78
#define GetCanvasPixel target_01ff8a38
#define gGraphicsColorPage target_021a2bb4
#define gGraphicsEditFrame target_021a2c88
#define gGraphicsEditTarget target_021a2c94
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern s16 gGraphicsEditColor; /* colour, probably (pixel value - 1) */
extern s32 gGraphicsColorPage;
extern s32 gGraphicsEditFrame; /* frame being edited */
extern u32 gGraphicsEditTarget; /* enum GraphicsEditTarget */
s32 GetCanvasPixel(GraphicsCanvas *, s32, s32);

/* The current surface of the frame being edited. */
#define EDIT_CANVAS (&editor->canvas[gGraphicsEditFrame][editor->canvasBuffer])

/* Returns 0 when pixel (x, y) of the edited frame already has the colour
 * gGraphicsEditColor, else 1; always 1 while gGraphicsColorPage is set. Pixels
 * hold colour + 1. A record slot has two colours only: 0 is pixel 1 and
 * 1 is pixel 14. */
s32 IsCanvasPixelDifferentFromColor(GraphicsEditor *editor, s32 x, s32 y) {
    if (gGraphicsColorPage != 0) {
        return 1;
    }
    if (gGraphicsEditTarget == GRAPHICS_EDIT_RECORD_SLOT) {
        if ((s32) gGraphicsEditColor >= 2) {
            return 1;
        }
        if ((gGraphicsEditColor == 0) && (GetCanvasPixel(EDIT_CANVAS, x, y) == 1)) {
            return 0;
        }
        if ((gGraphicsEditColor == 1) && (GetCanvasPixel(EDIT_CANVAS, x, y) == 0xE)) {
            return 0;
        }
        return 1;
    }
    if (gGraphicsEditColor != (GetCanvasPixel(EDIT_CANVAS, x, y) - 1)) {
        return 1;
    }
    return 0;
}
