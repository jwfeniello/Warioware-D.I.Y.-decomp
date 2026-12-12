/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ActivateEditorPanelForMode ov019_02205014_usa_m2c_objects_sweep_sp2p4_args
#define PositionEditorList target_02203818
#define SetControlPositionAndRefresh target_0200ef44
#define ShowEditorItemList target_022036f0
#define ConfigureEditorCursor target_02203a44
#define ActivateEditorPanel_02203c30 target_02203c30
#define ActivateEditorPanel_02203d00 target_02203d00
#define ActivateEditorPanel_02203dd0 target_02203dd0
#define ActivateEditorPanel_02203ea0 target_02203ea0
#define PositionEditorSelectionList target_02203fc4
#define PositionEditorPanel_022041c0 target_022041c0
#define RestoreEditorModeControls target_022051d8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;
#include "wwdiy/microgame_editor.h"

M2C_UNK SetControlPositionAndRefresh();
M2C_UNK ShowEditorItemList();
M2C_UNK PositionEditorList();
M2C_UNK ConfigureEditorCursor();
extern EditorCallback target_020bfc00;   /* the empty callback */
extern s32 ActivateEditorPanel_02203c30();
extern s32 ActivateEditorPanel_02203d00();
extern s32 ActivateEditorPanel_02203dd0();
extern s32 ActivateEditorPanel_02203ea0();
extern s32 PositionEditorSelectionList();
extern s32 PositionEditorPanel_022041c0();
void RestoreEditorModeControls();

/* Places panel 0xEC00 at (0, 147), then lays out the panel of the current
 * state: the item list in the top state, the list and panel in states 1-2,
 * the cursor (ConfigureEditorCursor) in states 8, 9, 11, 22 and others, one
 * of four panel layouts or the list for most other states, and the
 * selection list for the win-condition groups. Ends with
 * RestoreEditorModeControls. */
void ActivateEditorPanelForMode(MicrogameEditor *editor) {
    SetControlPositionAndRefresh(&editor->panelEC00, 0, 0x93);
    switch ((u32) editor->state.current) {
    default:
        break;
    case EDITOR_TOP:
        ShowEditorItemList(editor);
        break;
    case EDITOR_OBJECT_RULE:
    case 2:
        PositionEditorList(editor);
        PositionEditorPanel_022041c0(editor, target_020bfc00);
        break;
    case 8:
    case 9:
    case 11:
    case 22:
    case 34:
    case 36:
    case 38:
    case 44:
    case 45:
    case 47:
    case 51:
    case 52:
    case 54:
        ConfigureEditorCursor(editor);
        break;
    case 3:
    case 4:
    case 26:
    case 58:
    case 59:
        ActivateEditorPanel_02203dd0(editor);
        break;
    case 5:
    case 6:
    case 7:
    case EDITOR_PICK_CONDITION:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 25:
    case 27:
    case EDITOR_PICK_ACTION:
    case 32:
    case 33:
    case 41:
    case 42:
    case 43:
    case 50:
    case 57:
    case 60:
    case 61:
    case 62:
        PositionEditorList(editor);
        break;
    case EDITOR_WIN_GROUP:
        PositionEditorSelectionList(editor);
        break;
    case 39:
    case 40:
    case 55:
        ActivateEditorPanel_02203c30(editor);
        break;
    case 24:
    case 56:
    case 67:
        ActivateEditorPanel_02203d00(editor);
        break;
    case 31:
    case 37:
    case 49:
        ActivateEditorPanel_02203ea0(editor);
        break;
    }
    RestoreEditorModeControls(editor);
}

