/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TogglePatternTilingButton ov017_021e935c_usa_recovered_types
#define DrawSelectionFrame target_021f2d0c
#define ActivateButtonAndPlaySound target_02037bd4
#define AnimatePromptTextFromTable target_02037cf8
#define ClampCanvasScrollAndUpdateArrows target_021f180c
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

void DrawSelectionFrame(GraphicsEditor *);
void ActivateButtonAndPlaySound(GraphicsEditor *, GraphicsWidget *, s32, s32, s32);
void AnimatePromptTextFromTable(GraphicsEditor *, GraphicsWidget *, s32, s32);
void ClampCanvasScrollAndUpdateArrows(GraphicsEditor *);
void target_021f311c(GraphicsEditor *); /* DrawGraphicsCanvasBorder: repeats a 16x16 piece while patternTiled */

/* Press handler of the pattern tiling button: toggles patternTiled, redraws
 * the canvas view, frame and border, animates the button by whether
 * tiling is now off, and shows the prompt for the new state. */
void TogglePatternTilingButton(GraphicsEditor *editor, GraphicsWidget *button) {
    s32 tiled;
    s32 offLast;
    s32 off;
    u8 state;

    if (editor->patternTiled == 0) {
        tiled = 1;
    } else {
        tiled = 0;
    }
    editor->patternTiled = tiled;
    ClampCanvasScrollAndUpdateArrows(editor);
    DrawSelectionFrame(editor);
    target_021f311c(editor);
    state = editor->patternTiled;
    /* The same test twice (1 while tiling is off): with one variable the
     * code differs. */
    if (state == 0) {
        offLast = 1;
    } else {
        offLast = 0;
    }
    if (state == 0) {
        off = 1;
    } else {
        off = 0;
    }
    ActivateButtonAndPlaySound(editor, button, off, 1, offLast);
    AnimatePromptTextFromTable(editor, button, (s32) editor->patternTiled, 0);
}
