/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CommitCanvasRectFill ov017_021f1d0c_usa_layout
#define gGraphicsEditFrame target_021a2c88
#define GetCanvasClearColor target_021f5de8
#define FillCanvasRectangle target_02013a84
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern s32 gGraphicsEditFrame; /* frame being edited */
s32 GetCanvasClearColor(GraphicsEditor *);
void FillCanvasRectangle(GraphicsCanvas *, s32, s32, s32, s32, s32);

/* Option 1 of the selection tool (selectionOptionGroup) cuts instead of
 * copying: the first time a made or grabbed selection (steps 5, 6) is
 * committed, fills its rectangle in the current frame with the blank
 * colour. Sets selectionLifted so this happens once, turns buttons[8] off and
 * buttons[9] and [10] on. */
void CommitCanvasRectFill(GraphicsEditor *editor) {
    s32 step;

    step = editor->toolStep;
    if ((step != GRAPHICS_STEP_SELECTION_MADE) && (step != GRAPHICS_STEP_SELECTION_GRABBED)) {
        return;
    }
    if (editor->selectionLifted == 0) {
        editor->selectionLifted = 1;
        if (editor->selectionOptionGroup.selected == 1) {
            FillCanvasRectangle(&editor->canvas[gGraphicsEditFrame][editor->canvasBuffer],
                                editor->rectX0, editor->rectY0, editor->rectX1, editor->rectY1,
                                GetCanvasClearColor(editor));
        }
        editor->buttons[8].active = 0;
        editor->buttons[9].active = 1;
        editor->buttons[10].active = 1;
    }
}
