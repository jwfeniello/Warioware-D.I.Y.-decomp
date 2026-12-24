typedef unsigned char u8;
typedef unsigned short u16;
#include "wwdiy/graphics_editor.h"
/* A sample of the touch history. */
struct TouchPoint {
    u16 x, y;
};

extern "C" {
extern u8 gTouchInput[], gKeyInput[];
TouchPoint *GetTouchHistoryEntry(void *history, int index);
int GetClampedCanvasX(GraphicsEditor *, int), GetClampedCanvasY(GraphicsEditor *, int);
int ViewToCanvasX(GraphicsEditor *, int), ViewToCanvasY(GraphicsEditor *, int);
int GetCanvasTouchY(GraphicsCanvasControl *, int index);
int _s32_div_f(int num, int den);
void ClampInt_021e4664(int *value, int low, int high);
}
#pragma always_inline on
static inline int GetCanvasTouchX(GraphicsCanvasControl *control, int index) {
    short left = control->touchLeft;
    return (short)(GetTouchHistoryEntry(gTouchInput, index)->x - left);
}
static inline unsigned HeldKeys() { return gKeyInput[0x78] ? *(unsigned *)gKeyInput : 0; }

/* While the stylus drags on the canvas: sets the scroll direction when it
 * passes the edge of the shown part, and moves the second corner of the
 * shape, the stamp or the lifted selection to it. With L or R held a
 * selection moves in steps of 8 pixels. */
extern "C" void UpdateCanvasEdgeScroll(GraphicsEditor *editor, GraphicsCanvasControl *control)
{
    if (!editor->canvasTouchEnabled || !editor->touchSeen)
        return;
    int index = control->touchIndex;

    int x = GetClampedCanvasX(editor, GetCanvasTouchX(control, index));
    int y = GetClampedCanvasY(editor, GetCanvasTouchY(control, index));

    int width = editor->zoom * editor->imageWidth;
    int height = editor->zoom * editor->imageHeight;
    if (width > editor->viewMaxWidth)
        width = editor->viewMaxWidth;
    if (height > editor->viewMaxHeight)
        height = editor->viewMaxHeight;
    width /= editor->zoom;
    height /= editor->zoom;

    switch (editor->toolStep) {
    case 4:
    case 6:
    case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16:
        editor->edgeScrollX = 0;
        editor->edgeScrollY = 0;
        if (x <= editor->scrollX - width / 2 - 1)
            editor->edgeScrollX = -1;
        if (x > editor->scrollX + width / 2 - 1)
            editor->edgeScrollX = 1;
        if (y <= editor->scrollY - height / 2 - 1)
            editor->edgeScrollY = -1;
        if (y > editor->scrollY + height / 2 - 1)
            editor->edgeScrollY = 1;
        break;
    }

    switch (editor->toolStep) {
    case 3:
    case 19:
        editor->rectX1 = x;
        editor->rectY1 = y;
        break;
    case 2:
    case 17:
        editor->rectX1 = ViewToCanvasX(editor, GetCanvasTouchX(control, index));
        editor->rectY1 = ViewToCanvasY(editor, GetCanvasTouchY(control, index));
        break;
    case 4:
    case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16:
        editor->rectX1 = x;
        editor->rectY1 = y;
        ClampInt_021e4664(&editor->rectX1, editor->scrollX - width / 2, editor->scrollX + width / 2 - 1);
        ClampInt_021e4664(&editor->rectY1, editor->scrollY - height / 2, editor->scrollY + height / 2 - 1);
        break;
    case 6:
        editor->canvasChanged = 1;
        editor->selectionMoveX = x - editor->grabX;
        editor->selectionMoveY = y - editor->grabY;
        if (HeldKeys() & 0x300) {
            editor->selectionMoveX = (editor->selectionMoveX + 4) & ~7;
            editor->selectionMoveY = (editor->selectionMoveY + 4) & ~7;
        }
        break;
    }
}
