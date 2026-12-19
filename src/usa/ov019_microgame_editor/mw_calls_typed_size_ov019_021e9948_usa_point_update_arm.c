/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CloseEditorSubPanelAndRestoreControls ov019_021e9948_usa_point_update
#define gMicrogameEditorCallbacks target_0220b5e0
#define LoadEditingRule target_021fd4e8
#define PositionEditorPanel_0220421c target_0220421c
#define gNoCallback target_020bfc00
#define ClearEditorActionHighlights target_021fd344
#define GetEditorModePanel target_022059e8
#define SetMotionReverse target_0200ee2c
#define SetEditorPanelInputDisabled target_021e31d0
#define InvalidateEditorListItems target_021fc764
#define SetupScrolledPanelSlideA target_02203014
#define ClearEditorControlsDirtyFlag target_022036c0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
#define NULL 0

extern EditorCallback gNoCallback;     /* the empty callback */
extern EditorCallback gMicrogameEditorCallbacks[];   /* the editor's member callbacks */
u32 ClearEditorActionHighlights();
EditorPanel *GetEditorModePanel();
void SetMotionReverse();
void SetEditorPanelInputDisabled();
void InvalidateEditorListItems();
void LoadEditingRule();
void SetupScrolledPanelSlideA();
void ClearEditorControlsDirtyFlag();
void PositionEditorPanel_0220421c();

/* Closes a set-up panel without keeping its changes: enables the panel
 * input, reloads the editing copies from the game (LoadEditingRule),
 * starts a panel transition (CONTROL_BUSY), slides the panel of the current
 * state back in with callback 202 (this adjustment reduced by 0x70) to run
 * when it arrives, deactivates sceneControlC84 and moves the set-up panel
 * (PositionEditorPanel_0220421c, no callback). Outside
 * EDITOR_EDIT_WIN_CONDITION it clears the action highlights. Clears
 * CONTROL_ENABLED on toolbar controls 15-18 and the dirty flags, and marks
 * the list items for redrawing. */
void CloseEditorSubPanelAndRestoreControls(MicrogameEditor *editor) {
    EditorPanel *panel;

    SetEditorPanelInputDisabled(editor, 0);
    LoadEditingRule(editor);
    editor->control.flags |= CONTROL_BUSY;
    panel = GetEditorModePanel(editor);
    if (panel != NULL) {
        SetupScrolledPanelSlideA(editor, panel);
        {
            struct Point { s32 x, y; } point;
            point.x = gMicrogameEditorCallbacks[202].words[0];
            point.y = gMicrogameEditorCallbacks[202].words[1] - 0x70;
            *(struct Point *)&panel->onFinish = point;
        }
    }
    SetMotionReverse(&editor->sceneControlC84, 0);
    PositionEditorPanel_0220421c(editor, gNoCallback);
    if (editor->state.current != EDITOR_EDIT_WIN_CONDITION) {
        ClearEditorActionHighlights(editor);
    }
    editor->controls2AC8[15].inputFlags &= ~CONTROL_ENABLED;
    editor->controls2AC8[16].inputFlags &= ~CONTROL_ENABLED;
    editor->controls2AC8[17].inputFlags &= ~CONTROL_ENABLED;
    editor->controls2AC8[18].inputFlags &= ~CONTROL_ENABLED;
    ClearEditorControlsDirtyFlag(editor);
    InvalidateEditorListItems(editor);
}
