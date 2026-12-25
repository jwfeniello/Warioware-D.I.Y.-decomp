typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
u8 *AllocWithFlags(int bytes, int flags);
void MIi_CpuCopy32(u8 *from, u8 *to, int bytes), FreeHeapLocked(u8 *);
}

/* The selected image, one byte a pixel, row after row. */
struct SelectionImage {
    u8 pixels[4];
};
#define SELECTION_IMAGE(editor) ((SelectionImage *)(editor)->selectionPixels)

/* Halves a variable, a negative odd one is rounded down. */
#define HALVE(n)         \
    if (n >= 0)          \
        n = n / 2;       \
    else                 \
        n = (n - 1) / 2

/* Turns the selected piece a quarter clockwise: turns the image
 * (selectionPixels) through a heap copy, swaps its width and height and
 * moves the selection rectangle so that its centre stays. */
extern "C" void RotateSelectionBuffer(GraphicsEditor *editor) {
    u8 *turned;
    int width, height, bytes;
    int y, x;

    width = editor->selectionWidth;
    height = editor->selectionHeight;
    bytes = ((height * width + 3) / 4) * 4;
    turned = AllocWithFlags(bytes, 0);
    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            /* A row becomes a column, the top one the rightmost. */
            turned[x * height + (height - 1 - y)] = SELECTION_IMAGE(editor)->pixels[y * width + x];
        }
    }
    editor->selectionWidth = height;
    editor->selectionHeight = width;

    int centerX = editor->rectX0 + editor->rectX1 + 1;
    int centerY = editor->rectY0 + editor->rectY1 + 1;
    HALVE(centerX);
    HALVE(centerY);
    editor->rectX0 = centerX - ((unsigned)editor->selectionWidth >> 1);
    editor->rectY0 = centerY - ((unsigned)editor->selectionHeight >> 1);
    editor->rectX1 = editor->rectX0 + editor->selectionWidth - 1;
    editor->rectY1 = editor->rectY0 + editor->selectionHeight - 1;
    MIi_CpuCopy32(turned, editor->selectionPixels, bytes);
    FreeHeapLocked(turned);
}
