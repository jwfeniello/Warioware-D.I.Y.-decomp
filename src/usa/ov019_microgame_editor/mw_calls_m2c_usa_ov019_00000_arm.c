/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshEditorModePanelA ov019_021e583c_usa_m2c
#define CallWithFlagFalse ov019_021e330c_usa_m2c
#define SlideEditorTopBarIn ov019_021e0738_usa_m2c
#define SlideEditorTopBarOut ov019_021e0710_usa_m2c
#define ExitEditorSceneAndCommitSave_021e031c ov019_021e031c_usa_m2c
#define RefreshEditorModePanelB ov019_021e5f58_usa_m2c
#define CallSceneManagerFunc0202fee4_021e029c ov019_021e029c_usa_m2c
#define SetEditorPreviewRandomSequence ov019_021e023c_usa_m2c
#define CallSceneManagerFunc02030260 ov019_021e0250_usa_m2c
#define LoadEditorPanelTiles_Surface25A0 target_021f697c
#define gSaveManager target_021a2d24
#define SetRandomSequence target_01ff8178
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define CopyRecordBlockE5B9 target_0202fee4
#define CopyMicrogameObjectNames target_02030260
#define SetEditorPanelInputDisabled target_021e31d0
#define DrawObjectRuleList target_021f6a54
#define DrawWinConditionGroupList target_021f7188
#define LoadEditorModePanelTilemapA target_021f7d38
#define LoadEditorMenuRowsTilemap target_021f84ec
#define RefreshObjectSlotEditButtons target_021fab54
#define RefreshEditorRecordButtons target_021fae68
#define RefreshWinGroupToolbar target_021fccf0
#define RefreshEditorListEntryButtons target_021fd060
#define SetWidgetByteA94IfPrimary target_0202a4ec
#define CommitSaveWithWorkerSync target_0202c25c
#define CallInitializeScenePromptControls target_0203566c
#define SceneInit_021e078c target_021e078c
#define PrepareLessonTemplateRules target_0220672c
#define gSaveManagerHigh target_021cad24
#define gEditLock target_021a2c24
#define GetMenuSlotStateSecondary target_0202a4fc
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/microgame_editor.h"

 SetRandomSequence();
 MoveWidgetToAbsolutePositionAlt();
 SetWidgetByteA94IfPrimary();
 CommitSaveWithWorkerSync();
 CopyRecordBlockE5B9();
 CopyMicrogameObjectNames();
 CallInitializeScenePromptControls();
 SceneInit_021e078c();
 SetEditorPanelInputDisabled();
 target_021f1b0c();
 target_021f33e4();
 LoadEditorPanelTiles_Surface25A0();
 DrawObjectRuleList();
 DrawWinConditionGroupList();
 LoadEditorModePanelTilemapA();
 LoadEditorMenuRowsTilemap();
 RefreshObjectSlotEditButtons();
 RefreshEditorRecordButtons();
 RefreshWinGroupToolbar();
 RefreshEditorListEntryButtons();
 PrepareLessonTemplateRules();
extern M2C_UNK gSaveManager;
extern M2C_UNK target_021b5d24;
extern M2C_UNK gSaveManagerHigh;
extern s32 gEditLock;   /* EDIT_SESSION_LESSON while a lesson runs */
extern s32 target_021c5d24;
extern u8 target_021a2b70;
s32 GetMenuSlotStateSecondary();

/* Redraws the panel of the current state: the rule list (EDITOR_OBJECT_RULE),
 * the rule items (EDITOR_RULE_ITEM), the win-condition groups
 * (EDITOR_WIN_GROUP) or the win conditions of a group (EDITOR_WIN_CONDITION).
 * The two list states keep their scroll across the redraw. Ends the panel
 * transition (CONTROL_BUSY). RefreshEditorModePanelB is the same code. */
void RefreshEditorModePanelA(MicrogameEditor *editor) {
    s32 scroll;
    s32 scrollTarget;

    switch (editor->state.current) {
    case EDITOR_OBJECT_RULE:
        DrawObjectRuleList();
        LoadEditorModePanelTilemapA(editor);
        RefreshObjectSlotEditButtons(editor);
        break;
    case EDITOR_RULE_ITEM:
        scroll = editor->listScroll;
        scrollTarget = editor->listScrollTarget;
        target_021f1b0c(editor, 0, 0x11, 1);
        editor->listScroll = scroll;
        editor->listScrollTarget = scrollTarget;
        LoadEditorPanelTiles_Surface25A0(editor, 0x17, 1, editor->listScroll + editor->listRowOffset, editor->listVisibleRows);
        RefreshEditorRecordButtons(editor);
        break;
    case EDITOR_WIN_GROUP:
        DrawWinConditionGroupList();
        LoadEditorMenuRowsTilemap(editor);
        RefreshWinGroupToolbar(editor);
        break;
    case EDITOR_WIN_CONDITION:
        scroll = editor->listScroll;
        scrollTarget = editor->listScrollTarget;
        target_021f33e4(editor, 0, 0x11, 1);
        editor->listScroll = scroll;
        editor->listScrollTarget = scrollTarget;
        LoadEditorPanelTiles_Surface25A0(editor, 0x17, 1, editor->listScroll + editor->listRowOffset, editor->listVisibleRows);
        RefreshEditorListEntryButtons(editor);
        break;
    }
    editor->control.flags = (u8) (editor->control.flags & ~CONTROL_BUSY);
}

/* Enables input on the editor panels (SetEditorPanelInputDisabled(editor, 0)). */
void CallWithFlagFalse(MicrogameEditor *editor) {
    SetEditorPanelInputDisabled(editor, 0);
}

/* Slides the top bar down to y 0 over 8 frames. */
void SlideEditorTopBarIn(MicrogameEditor *editor) {
    MoveWidgetToAbsolutePositionAlt(&editor->topBar, 0, 0, 8, 4);
}

/* Slides the top bar up to y -32 over 8 frames. */
void SlideEditorTopBarOut(MicrogameEditor *editor) {
    MoveWidgetToAbsolutePositionAlt(&editor->topBar, 0, -0x20, 8, 4);
}

/* Leaves the editor. In a lesson it first sets data_021a2b70, prepares the
 * lesson's template rules and, when the menu slot stored at
 * data_021cad24 + 0xB54 is in state 1, marks it 2 and commits the save. */
void ExitEditorSceneAndCommitSave_021e031c(MicrogameEditor *editor) {
    s32 slot;

    CallInitializeScenePromptControls();
    if (gEditLock == EDIT_SESSION_LESSON) {
        target_021a2b70 = 1;
        PrepareLessonTemplateRules(editor);
        slot = *(s32 *)((u8 *)&gSaveManagerHigh + 0xB54);
        if (GetMenuSlotStateSecondary(&gSaveManager, 0, slot) == 1) {
            SetWidgetByteA94IfPrimary(&gSaveManager, 0, slot, 2);
            CommitSaveWithWorkerSync(&gSaveManager);
        }
    }
    SceneInit_021e078c(editor);
}

/* The same code as RefreshEditorModePanelA. */
void RefreshEditorModePanelB(MicrogameEditor *editor) {
    s32 scroll;
    s32 scrollTarget;

    switch (editor->state.current) {
    case EDITOR_OBJECT_RULE:
        DrawObjectRuleList();
        LoadEditorModePanelTilemapA(editor);
        RefreshObjectSlotEditButtons(editor);
        break;
    case EDITOR_RULE_ITEM:
        scroll = editor->listScroll;
        scrollTarget = editor->listScrollTarget;
        target_021f1b0c(editor, 0, 0x11, 1);
        editor->listScroll = scroll;
        editor->listScrollTarget = scrollTarget;
        LoadEditorPanelTiles_Surface25A0(editor, 0x17, 1, editor->listScroll + editor->listRowOffset, editor->listVisibleRows);
        RefreshEditorRecordButtons(editor);
        break;
    case EDITOR_WIN_GROUP:
        DrawWinConditionGroupList();
        LoadEditorMenuRowsTilemap(editor);
        RefreshWinGroupToolbar(editor);
        break;
    case EDITOR_WIN_CONDITION:
        scroll = editor->listScroll;
        scrollTarget = editor->listScrollTarget;
        target_021f33e4(editor, 0, 0x11, 1);
        editor->listScroll = scroll;
        editor->listScrollTarget = scrollTarget;
        LoadEditorPanelTiles_Surface25A0(editor, 0x17, 1, editor->listScroll + editor->listRowOffset, editor->listVisibleRows);
        RefreshEditorListEntryButtons(editor);
        break;
    }
    editor->control.flags = (u8) (editor->control.flags & ~CONTROL_BUSY);
}

/* Calls CopyRecordBlockE5B9(&data_021b5d24, data_021c5d24) on the loaded
 * game data (0xE5B9 is GAME_WIN_CONDITIONS). */
void CallSceneManagerFunc0202fee4_021e029c(void) {
    CopyRecordBlockE5B9(&target_021b5d24, target_021c5d24);
}

/* Gives the preview's random generator a fixed sequence:
 * SetRandomSequence(&editor->runtime.random, sequence, count) stores the
 * sequence and its length and restarts it. */
void SetEditorPreviewRandomSequence(MicrogameEditor *editor, unsigned *sequence, int count) {
    SetRandomSequence(&editor->runtime.random, sequence, count);
}

/* CopyMicrogameObjectNames(&data_021b5d24, data_021c5d24). */
void CallSceneManagerFunc02030260(void) {
    CopyMicrogameObjectNames(&target_021b5d24, target_021c5d24);
}
