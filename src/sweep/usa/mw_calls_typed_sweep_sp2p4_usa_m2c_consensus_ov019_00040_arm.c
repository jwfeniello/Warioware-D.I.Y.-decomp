/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawMenuRowsForCurrentMode ov019_021e62ac_usa_m2c_consensus_sweep_sp2p4_natural
#define DrawMenuRowMessages_021f6a54 target_021f6a54
#define DrawMenuRowMessages_021f7188 target_021f7188
#define LoadEditorModePanelTilemapA target_021f7d38
#define LoadEditorMenuRowsTilemap target_021f84ec
#define RefreshObjectSlotEditButtons target_021fab54
#define RefreshEditorSlotButtons target_021fccf0
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

void DrawMenuRowMessages_021f6a54(MicrogameEditor *);
void DrawMenuRowMessages_021f7188(MicrogameEditor *);
void LoadEditorModePanelTilemapA(MicrogameEditor *);
void LoadEditorMenuRowsTilemap(MicrogameEditor *);
void RefreshObjectSlotEditButtons(MicrogameEditor *);
void RefreshEditorSlotButtons(MicrogameEditor *);

/* Redraws the rule list (EDITOR_OBJECT_RULE) or the win-condition groups
 * (EDITOR_WIN_GROUP), then ends the panel transition. */
void DrawMenuRowsForCurrentMode(MicrogameEditor *editor) {
    s32 state;

    state = editor->state.current;
    switch (state) {
    case EDITOR_OBJECT_RULE:
        DrawMenuRowMessages_021f6a54(editor);
        LoadEditorModePanelTilemapA(editor);
        RefreshObjectSlotEditButtons(editor);
        break;
    case EDITOR_WIN_GROUP:
        DrawMenuRowMessages_021f7188(editor);
        LoadEditorMenuRowsTilemap(editor);
        RefreshEditorSlotButtons(editor);
        break;
    }
    editor->control.flags = (u8) (editor->control.flags & ~CONTROL_BUSY);
}
