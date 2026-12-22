typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
#include "wwdiy/decls/main_graphics.h"

void RestartMicrogameRuntime();
void PositionObjectSpriteOverlays();
extern EditorCallback gNoCallback;   /* the empty callback */

/* Restarts the preview runtime, repositions the overlays of every object
 * sprite on the stage display, hides control 6 of the group at 0x6488, shows
 * the first-tab panel only on tab 0, ends the panel transition and clears
 * the scene's finish callback. */
void ResetEditorPreviewControls(MicrogameEditor *editor) {
    s32 showFirstTab;
    s32 object;

    RestartMicrogameRuntime(&editor->runtime);
    object = 0;
    do {
        PositionObjectSpriteOverlays(&editor->stageDisplay.sprites[object]);
        object += 1;
    } while (object < EDITOR_OBJECTS);
    SetControlVisibility(&editor->controls6488[6], 0);
    if (editor->tab == 0) {
        showFirstTab = 1;
    } else {
        showFirstTab = 0;
    }
    SetControlVisibility(&editor->firstTabPanel, showFirstTab);
    editor->control.flags = (u8) (editor->control.flags & ~CONTROL_BUSY);
    editor->control.onFinish = gNoCallback;
}
