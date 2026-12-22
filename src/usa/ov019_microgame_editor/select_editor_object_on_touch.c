typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
#include "wwdiy/decls/main_menu_ui.h"
#include "wwdiy/decls/main_system.h"

extern EditorCallback gMicrogameEditorCallbacks[];   /* the editor's member callbacks */
extern u8 gTouchInput[];               /* touch input state */
void ResetEditorIdleTimer();
void RefreshEditorObjectToolbar();
void ShowObjectInfoPanel();
void PositionEditorPanel_02204278();

/* The touch area of the stage: x 32-223, y 32-159. */
#define STAGE_LEFT 0x20
#define STAGE_RIGHT 0xE0
#define STAGE_TOP 0x20
#define STAGE_BOTTOM 0xA0

/* Touch handler of an object on the paused preview stage: when the preview
 * is paused, the object (the control's id) is not already the chosen one
 * and the touch is inside the stage, makes it the selected and chosen
 * object, shows the cursor widget, slides the set-up panel down with
 * callback 102 (this adjustment reduced by 0x70) to run when it arrives,
 * hides the panel, refreshes the object toolbar, plays sound 14 and resets
 * the idle timer. The touch position is read again for each test, as in
 * the retail code. */
void SelectEditorObjectOnTouch(MicrogameEditor *editor, EditorControl *control) {
    EditorCallback callback;
    u8 object;

    if (editor->runtime.paused != 0 && editor->chosenObject != control->id) {
        if ((u32) GetTouchPosition(gTouchInput)[0] >= STAGE_LEFT &&
            (u32) GetTouchPosition(gTouchInput)[0] < STAGE_RIGHT &&
            (u32) GetTouchPosition(gTouchInput)[1] >= STAGE_TOP &&
            (u32) GetTouchPosition(gTouchInput)[1] < STAGE_BOTTOM) {
            object = control->id;
            editor->object = object;
            editor->chosenObject = object;
            ShowObjectInfoPanel(editor);
            callback = gMicrogameEditorCallbacks[102];
            callback.words[1] -= 0x70;
            PositionEditorPanel_02204278(editor, callback);
            ReturnMessageBar(editor);
            RefreshEditorObjectToolbar(editor, 0, 0, 0);
            PlaySoundEffect(editor->soundEffects, 0xE);
            ResetEditorIdleTimer(editor);
        }
    }
}
