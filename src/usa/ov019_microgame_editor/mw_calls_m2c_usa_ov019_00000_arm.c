/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshEditorModePanelA ov019_021e583c_usa_m2c
#define CallWithFlagFalse ov019_021e330c_usa_m2c
#define SlideEditorTopBarIn ov019_021e0738_usa_m2c
#define SlideEditorTopBarOut ov019_021e0710_usa_m2c
#define ExitEditorSceneAndCommitSave_021e031c ov019_021e031c_usa_m2c
#define RefreshEditorModePanelB ov019_021e5f58_usa_m2c
#define RestoreEditedWinConditions ov019_021e029c_usa_m2c
#define SetEditorPreviewRandomSequence ov019_021e023c_usa_m2c
#define RestoreEditedObjectOrder ov019_021e0250_usa_m2c
#define LoadEditorPanelTiles_Surface25A0 target_021f697c
#define gSaveManager target_021a2d24
#define SetRandomSequence target_01ff8178
#define MoveDisplayObjectTo target_0200f084
#define CopyGameWinConditions target_0202fee4
#define CopyGameObjectOrder target_02030260
#define SetEditorPanelInputDisabled target_021e31d0
#define DrawEditedRuleText target_021f1b0c
#define DrawWinGroupText target_021f33e4
#define DrawObjectRuleList target_021f6a54
#define DrawWinConditionGroupList target_021f7188
#define LoadEditorModePanelTilemapA target_021f7d38
#define LoadEditorMenuRowsTilemap target_021f84ec
#define RefreshObjectSlotEditButtons target_021fab54
#define RefreshEditorRecordButtons target_021fae68
#define RefreshWinGroupToolbar target_021fccf0
#define RefreshEditorListEntryButtons target_021fd060
#define SetTechniqueStatus target_0202a4ec
#define WriteSaveAndWait target_0202c25c
#define StartSceneBase target_0203566c
#define InitMicrogameEditorScene target_021e078c
#define PrepareLessonTemplateRules target_0220672c
#define gSaveManagerHigh target_021cad24
#define gEditLock target_021a2c24
#define GetTechniqueStatus target_0202a4fc
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

s32 SetRandomSequence();
s32 MoveDisplayObjectTo();
s32 SetTechniqueStatus();
s32 WriteSaveAndWait();
s32 CopyGameWinConditions();
s32 CopyGameObjectOrder();
s32 StartSceneBase();
s32 InitMicrogameEditorScene();
s32 SetEditorPanelInputDisabled();
s32 DrawEditedRuleText();
s32 DrawWinGroupText();
s32 LoadEditorPanelTiles_Surface25A0();
s32 DrawObjectRuleList();
s32 DrawWinConditionGroupList();
s32 LoadEditorModePanelTilemapA();
s32 LoadEditorMenuRowsTilemap();
s32 RefreshObjectSlotEditButtons();
s32 RefreshEditorRecordButtons();
s32 RefreshWinGroupToolbar();
s32 RefreshEditorListEntryButtons();
s32 PrepareLessonTemplateRules();
extern u8 gSaveManager[];
extern u8 target_021b5d24[];
extern u8 gSaveManagerHigh[];
extern s32 gEditLock;   /* EDIT_SESSION_LESSON while a lesson runs */
extern s32 target_021c5d24;
extern u8 target_021a2b70;
s32 GetTechniqueStatus();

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
        DrawEditedRuleText(editor, 0, 0x11, 1);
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
        DrawWinGroupText(editor, 0, 0x11, 1);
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
    MoveDisplayObjectTo(&editor->topBar, 0, 0, 8, 4);
}

/* Slides the top bar up to y -32 over 8 frames. */
void SlideEditorTopBarOut(MicrogameEditor *editor) {
    MoveDisplayObjectTo(&editor->topBar, 0, -0x20, 8, 4);
}

/* Leaves the editor. In a lesson it first sets data_021a2b70, prepares the
 * lesson's template rules and, when the menu slot stored at data_021cad24 +
 * 0xB54 is in state 1, marks it 2 and commits the save. */
void ExitEditorSceneAndCommitSave_021e031c(MicrogameEditor *editor) {
    s32 slot;

    StartSceneBase();
    if (gEditLock == EDIT_SESSION_LESSON) {
        target_021a2b70 = 1;
        PrepareLessonTemplateRules(editor);
        slot = *(s32 *)((u8 *)gSaveManagerHigh + 0xB54);
        if (GetTechniqueStatus(gSaveManager, 0, slot) == 1) {
            SetTechniqueStatus(gSaveManager, 0, slot, 2);
            WriteSaveAndWait(gSaveManager);
        }
    }
    InitMicrogameEditorScene(editor);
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
        DrawEditedRuleText(editor, 0, 0x11, 1);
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
        DrawWinGroupText(editor, 0, 0x11, 1);
        editor->listScroll = scroll;
        editor->listScrollTarget = scrollTarget;
        LoadEditorPanelTiles_Surface25A0(editor, 0x17, 1, editor->listScroll + editor->listRowOffset, editor->listVisibleRows);
        RefreshEditorListEntryButtons(editor);
        break;
    }
    editor->control.flags = (u8) (editor->control.flags & ~CONTROL_BUSY);
}

/* Calls CopyGameWinConditions(&gWorkCreation, data_021c5d24) on the loaded
 * game data (0xE5B9 is GAME_WIN_CONDITIONS). */
void RestoreEditedWinConditions(void) {
    CopyGameWinConditions(target_021b5d24, target_021c5d24);
}

/* Gives the preview's random generator a fixed sequence:
 * SetRandomSequence(&editor->runtime.random, sequence, count) stores the
 * sequence and its length and restarts it. */
void SetEditorPreviewRandomSequence(MicrogameEditor *editor, unsigned *sequence, int count) {
    SetRandomSequence(&editor->runtime.random, sequence, count);
}

/* CopyGameObjectOrder(&gWorkCreation, data_021c5d24). */
void RestoreEditedObjectOrder(void) {
    CopyGameObjectOrder(target_021b5d24, target_021c5d24);
}
