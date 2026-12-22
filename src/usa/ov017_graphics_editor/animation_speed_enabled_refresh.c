typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_menu_ui.h"

void SetObjectArtRate();
void RefreshGraphicsEditorState();
void DrawObjectSizeChange_021eda54();
extern GraphicsAppState gSaveManagerHigh;
extern s32 gGraphicsEditObject; /* object being edited */
extern s32 gGraphicsEditAnimation; /* its animation */

/* Writes subPanelToggle into a byte of the edited animation
 * (SetObjectArtRate), shows prompt 0xF002C ("You didn't change the
 * art animation speed!") and refreshes the editor. */
void CancelAnimationSpeed(GraphicsEditor *editor) {
    SetObjectArtRate(gSaveManagerHigh.game, gGraphicsEditObject, gGraphicsEditAnimation, (u8) editor->subPanelToggle);
    ShowBarTextThenDefault(editor, GetMessageString(gMessageBank, 0xF002C));
    RefreshGraphicsEditorState(editor);
}

/* Draws the tile cost of adding a frame (DrawObjectSizeChange_021eda54
 * with subtract set). */
void SetEnabledTrue(GraphicsEditor *editor) {
    DrawObjectSizeChange_021eda54(editor, 1);
}

/* Calls RefreshGraphicsEditorState with the arguments this callback
 * received (they stay in the registers). */
void CallRefreshGraphicsEditorState(void) {
    RefreshGraphicsEditorState();
}

/* Draws the tile cost of removing a frame (DrawObjectSizeChange_021eda54
 * with subtract clear). */
void SetEnabledFalse(GraphicsEditor *editor) {
    DrawObjectSizeChange_021eda54(editor, 0);
}
