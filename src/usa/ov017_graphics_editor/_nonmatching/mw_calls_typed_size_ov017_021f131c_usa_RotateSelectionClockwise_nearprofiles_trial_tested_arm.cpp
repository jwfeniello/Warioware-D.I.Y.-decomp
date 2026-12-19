/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RotateSelectionBuffer ov017_021f131c_usa_RotateSelectionClockwise_v0
#define AllocWithFlags target_02002730
#define MIi_CpuCopy32 target_02095540
#define FreeHeapLocked target_0200274c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
u8 *AllocWithFlags(int bytes, int flags);
void MIi_CpuCopy32(u8 *from, u8 *to, int bytes), FreeHeapLocked(u8 *);
}

/* Half of a number, a negative odd one rounded down. */
#define HALF(n) ((n) >= 0 ? (n) / 2 : ((n) - 1) / 2)

/* Turns the selected piece a quarter clockwise: turns the image
 * (selectionPixels, one byte a pixel) through a heap copy, swaps its width
 * and height and moves the selection rectangle so that its centre stays. */
extern "C" void RotateSelectionBuffer(GraphicsEditor *editor) {
    int width = editor->selectionWidth, height = editor->selectionHeight;
    int bytes = ((height * width + 3) / 4) * 4;
    u8 *turned = AllocWithFlags(bytes, 0);
    u8 *pixels = editor->selectionPixels;
    for (int y = 0; y < height; y++)
        for (int x = 0; x < width; x++)
            /* row x, column height - 1 - y */
            (turned + ((x + 1) * height - y))[-1] = (pixels + y * width)[x];
    editor->selectionWidth = height;
    editor->selectionHeight = width;
    int centerX = editor->rectX0 + editor->rectX1 + 1;
    int centerY = editor->rectY0 + editor->rectY1 + 1;
    centerX = HALF(centerX);
    centerY = HALF(centerY);
    editor->rectX0 = centerX - ((unsigned)editor->selectionWidth >> 1);
    editor->rectY0 = centerY - ((unsigned)editor->selectionHeight >> 1);
    editor->rectX1 = editor->rectX0 + editor->selectionWidth - 1;
    editor->rectY1 = editor->rectY0 + editor->selectionHeight - 1;
    MIi_CpuCopy32(turned, editor->selectionPixels, bytes);
    FreeHeapLocked(turned);
}
