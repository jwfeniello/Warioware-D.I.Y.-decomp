/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshEditorModePanelA ov019_021e583c_usa_m2c
#define CallWithFlagFalse ov019_021e330c_usa_m2c
#define FadeInScreen_021e0738 ov019_021e0738_usa_m2c
#define FadeOutScreen_021e0710 ov019_021e0710_usa_m2c
#define ExitEditorSceneAndCommitSave_021e031c ov019_021e031c_usa_m2c
#define RefreshEditorModePanelB ov019_021e5f58_usa_m2c
#define CallSceneManagerFunc0202fee4_021e029c ov019_021e029c_usa_m2c
#define ProcessField53138 ov019_021e023c_usa_m2c
#define CallSceneManagerFunc02030260 ov019_021e0250_usa_m2c
#define LoadEditorPanelTiles_Surface25A0 target_021f697c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define DrawMenuRowMessages_021f6a54 target_021f6a54
#define DrawMenuRowMessages_021f7188 target_021f7188
#define LoadEditorModePanelTilemapA target_021f7d38
#define LoadEditorMenuRowsTilemap target_021f84ec
#define RefreshObjectSlotEditButtons target_021fab54
#define RefreshEditorRecordButtons target_021fae68
#define RefreshEditorSlotButtons target_021fccf0
#define RefreshEditorListEntryButtons target_021fd060
#define SetPairAndClear target_01ff8178
#define SetWidgetByteA94IfPrimary target_0202a4ec
#define CommitSaveWithWorkerSync target_0202c25c
#define CopyRecordBlockE5B9 target_0202fee4
#define CopyMicrogameObjectNames target_02030260
#define CallInitializeScenePromptControls target_0203566c
#define SceneInit_021e078c target_021e078c
#define SetEditorPanelInputDisabled target_021e31d0
#define PrepareLessonTemplateRules target_0220672c
#define GetMenuSlotStateSecondary target_0202a4fc
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/microgame_editor.h"

 SetPairAndClear();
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
 DrawMenuRowMessages_021f6a54();
 DrawMenuRowMessages_021f7188();
 LoadEditorModePanelTilemapA();
 LoadEditorMenuRowsTilemap();
 RefreshObjectSlotEditButtons();
 RefreshEditorRecordButtons();
 RefreshEditorSlotButtons();
 RefreshEditorListEntryButtons();
 PrepareLessonTemplateRules();
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021b5d24;
extern M2C_UNK target_021cad24;
extern s32 target_021a2c24;   /* EDIT_SESSION_LESSON while a lesson runs */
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
        DrawMenuRowMessages_021f6a54();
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
        DrawMenuRowMessages_021f7188();
        LoadEditorMenuRowsTilemap(editor);
        RefreshEditorSlotButtons(editor);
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
void FadeInScreen_021e0738(MicrogameEditor *editor) {
    MoveWidgetToAbsolutePositionAlt(&editor->topBar, 0, 0, 8, 4);
}

/* Slides the top bar up to y -32 over 8 frames. */
void FadeOutScreen_021e0710(MicrogameEditor *editor) {
    MoveWidgetToAbsolutePositionAlt(&editor->topBar, 0, -0x20, 8, 4);
}

/* Leaves the editor. In a lesson it first sets data_021a2b70, prepares the
 * lesson's template rules and, when the menu slot stored at
 * data_021cad24 + 0xB54 is in state 1, marks it 2 and commits the save. */
void ExitEditorSceneAndCommitSave_021e031c(MicrogameEditor *editor) {
    s32 slot;

    CallInitializeScenePromptControls();
    if (target_021a2c24 == EDIT_SESSION_LESSON) {
        target_021a2b70 = 1;
        PrepareLessonTemplateRules(editor);
        slot = *(s32 *)((u8 *)&target_021cad24 + 0xB54);
        if (GetMenuSlotStateSecondary(&target_021a2d24, 0, slot) == 1) {
            SetWidgetByteA94IfPrimary(&target_021a2d24, 0, slot, 2);
            CommitSaveWithWorkerSync(&target_021a2d24);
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
        DrawMenuRowMessages_021f6a54();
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
        DrawMenuRowMessages_021f7188();
        LoadEditorMenuRowsTilemap(editor);
        RefreshEditorSlotButtons(editor);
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
 * SetPairAndClear(&editor->runtime.random, sequence, count) stores the
 * sequence and its length and restarts it. */
void ProcessField53138(MicrogameEditor *editor, unsigned *sequence, int count) {
    SetPairAndClear(&editor->runtime.random, sequence, count);
}

/* CopyMicrogameObjectNames(&data_021b5d24, data_021c5d24). */
void CallSceneManagerFunc02030260(void) {
    CopyMicrogameObjectNames(&target_021b5d24, target_021c5d24);
}
