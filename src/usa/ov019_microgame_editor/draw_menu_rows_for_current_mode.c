typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

void DrawObjectRuleList(MicrogameEditor *);
void DrawWinConditionGroupList(MicrogameEditor *);
void LoadEditorModePanelTilemapA(MicrogameEditor *);
void LoadEditorMenuRowsTilemap(MicrogameEditor *);
void RefreshObjectSlotEditButtons(MicrogameEditor *);
void RefreshWinGroupToolbar(MicrogameEditor *);

/* Redraws the rule list (EDITOR_OBJECT_RULE) or the win-condition groups
 * (EDITOR_WIN_GROUP), then ends the panel transition. */
void DrawMenuRowsForCurrentMode(MicrogameEditor *editor) {
    s32 state;

    state = editor->state.current;
    switch (state) {
    case EDITOR_OBJECT_RULE:
        DrawObjectRuleList(editor);
        LoadEditorModePanelTilemapA(editor);
        RefreshObjectSlotEditButtons(editor);
        break;
    case EDITOR_WIN_GROUP:
        DrawWinConditionGroupList(editor);
        LoadEditorMenuRowsTilemap(editor);
        RefreshWinGroupToolbar(editor);
        break;
    }
    editor->control.flags = (u8) (editor->control.flags & ~CONTROL_BUSY);
}
