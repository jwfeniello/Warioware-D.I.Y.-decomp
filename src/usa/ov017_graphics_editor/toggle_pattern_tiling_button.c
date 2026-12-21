typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

void DrawSelectionFrame(GraphicsEditor *);
void ShowButtonStateAndPlaySound(GraphicsEditor *, GraphicsWidget *, s32, s32, s32);
void ShowTimedButtonHint(GraphicsEditor *, GraphicsWidget *, s32, s32);
void ClampCanvasScrollAndUpdateArrows(GraphicsEditor *);
void target_021f311c(GraphicsEditor *); /* ShowEditedImageOnSubScreen: repeats a 16x16 piece while patternTiled */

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
    ShowButtonStateAndPlaySound(editor, button, off, 1, offLast);
    ShowTimedButtonHint(editor, button, (s32) editor->patternTiled, 0);
}
