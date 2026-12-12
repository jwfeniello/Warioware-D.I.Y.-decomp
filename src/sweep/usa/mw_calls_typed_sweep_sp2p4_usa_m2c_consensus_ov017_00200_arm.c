/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsCanvasPixelDifferentFromColor ov017_021f50a8_usa_m2c_consensus_sweep_sp2p4_byte
#define GetCanvasPixel target_01ff8a38
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern s16 target_021a2b78; /* colour, probably (pixel value - 1) */
extern s32 target_021a2bb4;
extern s32 target_021a2c88; /* frame being edited */
extern u32 target_021a2c94; /* enum GraphicsEditTarget */
s32 GetCanvasPixel(GraphicsCanvas *, s32, s32);

/* The current surface of the frame being edited. */
#define EDIT_CANVAS (&editor->canvas[target_021a2c88][editor->canvasBuffer])

/* Returns 0 when pixel (x, y) of the edited frame already has the colour
 * target_021a2b78, else 1; always 1 while target_021a2bb4 is set. Pixels
 * hold colour + 1. A record slot has two colours only: 0 is pixel 1 and
 * 1 is pixel 14. */
s32 IsCanvasPixelDifferentFromColor(GraphicsEditor *editor, s32 x, s32 y) {
    if (target_021a2bb4 != 0) {
        return 1;
    }
    if (target_021a2c94 == GRAPHICS_EDIT_RECORD_SLOT) {
        if ((s32) target_021a2b78 >= 2) {
            return 1;
        }
        if ((target_021a2b78 == 0) && (GetCanvasPixel(EDIT_CANVAS, x, y) == 1)) {
            return 0;
        }
        if ((target_021a2b78 == 1) && (GetCanvasPixel(EDIT_CANVAS, x, y) == 0xE)) {
            return 0;
        }
        return 1;
    }
    if (target_021a2b78 != (GetCanvasPixel(EDIT_CANVAS, x, y) - 1)) {
        return 1;
    }
    return 0;
}
