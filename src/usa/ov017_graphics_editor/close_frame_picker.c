typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/graphics_editor.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_game_systems.h"

/* Entry 34 of the callback table: ShowGraphicsEditorMainControls. */
#define CALLBACK_SHOW_MAIN_CONTROLS 34

extern GraphicsCallback gPaintScreenCallbacks[]; /* the callback table */

/* Press handler of picker button [34] while an animation is picked: closes
 * the frame picker. Starts the grid control animation with
 * ShowGraphicsEditorMainControls as its end callback (the table entry
 * with the this adjustment of the scene's control at 0x38). */
void CloseFramePicker(GraphicsEditor *editor, GraphicsWidget *button) {
    ShowButtonStateAndPlaySound(editor, button, 0, 1, 0);
    StartDisplayFade(editor->gridControl, 2, 0x10, 0x10, 1);
    {
        GraphicsCallback callback = gPaintScreenCallbacks[CALLBACK_SHOW_MAIN_CONTROLS];
        callback.thisAdjust -= 0x70;
        editor->gridControlCallback = callback;
    }
}
