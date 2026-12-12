/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CancelEditorChoiceStep ov019_021ef828_usa_m2c_consensus_sweep_sp2p4_aggregate
#define BackOutOfEditorRuleStep ov019_021ef94c_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ResetEditorControlCallbacks ov019_021efb04_usa_m2c_consensus_sweep_sp2p4_aggregate
#define AdvanceSequenceCounter target_02001c50
#define gNoCallback target_020bfc00
#define SetControlVisibility target_0200ea20
#define LoadEditorRecordControls target_021fdb88
#define PlaySoundIfEnabled target_02005b84
#define StopSoundHandle_02005be0 target_02005be0
#define SetControlPositionAndRefresh target_0200ef44
#define LoadEditorChoiceGrid target_021fe0d0
#define gSaveManagerHigh target_021cad24
#define IsObjectRuleSlotUsed target_02030a34
#define IsSceneEnabled target_02039dbc
#define SeekControlAnimationToEnd target_0200e360
#define UpdateAnimationTimer target_0200d814
#define SelectFirstEditorTab target_021e8274
#define RefreshEditorObjectToolbar target_021fd5b0
#define OpenEditorObjectChoice target_021ffe5c
#define OpenWinConditionGroupList target_02202c3c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/microgame_editor.h"
#define NULL 0

extern EditorCallback gNoCallback;   /* the empty callback */
extern M2C_UNK gSaveManagerHigh;
s32 IsObjectRuleSlotUsed(void *, s32, s32);
s32 IsSceneEnabled(void);
u32 SeekControlAnimationToEnd(void *);
void AdvanceSequenceCounter(EditorStateMachine *, s32);
void PlaySoundIfEnabled(void *, s32);
void StopSoundHandle_02005be0(void *, s32);
void UpdateAnimationTimer(void *);
void SetControlVisibility(void *, s32);
void SetControlPositionAndRefresh(void *, s16, s16);
void SelectFirstEditorTab(MicrogameEditor *, void *);
void RefreshEditorObjectToolbar(MicrogameEditor *, s32, s32, s32);
void LoadEditorRecordControls(MicrogameEditor *, s32);
void LoadEditorChoiceGrid(MicrogameEditor *, s32);
void OpenEditorObjectChoice(MicrogameEditor *, s32);
void OpenWinConditionGroupList(MicrogameEditor *, s32);

/* The game being edited: the pointer at data_021cad24 + 0xB2C (CurrentGame).
 * The relocation names data_021cad24, so it is addressed from there. */
#define EDITED_GAME (*(void **)((u8 *)&gSaveManagerHigh + 0xB2C))

/* Each state change below sets state.next and runs AdvanceSequenceCounter
 * at once, which switches to it. */

/* Closes the set-up panel `panel` of a condition, action or win condition
 * and returns to the grid of kinds it was picked from. */
void CancelEditorChoiceStep(MicrogameEditor *editor, EditorControl *panel) {
    s32 state;

    panel->onUpdate = gNoCallback;
    panel->onFinish = gNoCallback;
    SetControlVisibility(panel, 0);
    SetControlPositionAndRefresh(panel, 0, 0);
    SetControlVisibility(&editor->listPanelA, 0);
    StopSoundHandle_02005be0(editor->sound29E0, 0);
    editor->controls2AC8[17].inputFlags = (u8) (editor->controls2AC8[17].inputFlags & ~CONTROL_ENABLED);
    SeekControlAnimationToEnd(&editor->controls2AC8[17]);
    state = editor->state.current;
    switch (state) {
    case EDITOR_EDIT_CONDITION:
        editor->state.next = EDITOR_PICK_CONDITION;
        AdvanceSequenceCounter(&editor->state, 0);
        LoadEditorChoiceGrid(editor, 0);
        return;
    case EDITOR_EDIT_ACTION:
        editor->state.next = EDITOR_PICK_ACTION;
        AdvanceSequenceCounter(&editor->state, 0);
        LoadEditorChoiceGrid(editor, 0);
        return;
    case EDITOR_EDIT_WIN_CONDITION:
        editor->state.next = EDITOR_PICK_WIN_CONDITION;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorObjectChoice(editor, 0);
        return;
    }
}

/* Closes `panel` and goes back one step: from state 12 to the rule list
 * when the rule is in use, else to the top state (object toolbar, first
 * tab, and PlaySoundIfEnabled(sound29E8, 0x168) when the scene is
 * enabled); from a condition or action set-up to the rule list;
 * from a win-condition set-up to the win-condition groups. */
void BackOutOfEditorRuleStep(MicrogameEditor *editor, EditorControl *panel) {
    s32 state;

    panel->onUpdate = gNoCallback;
    panel->onFinish = gNoCallback;
    SetControlVisibility(panel, 0);
    SetControlPositionAndRefresh(panel, 0, 0);
    SetControlVisibility(&editor->listPanelA, 0);
    StopSoundHandle_02005be0(editor->sound29E0, 0);
    state = editor->state.current;
    switch (state) {
    case 12:
        if (IsObjectRuleSlotUsed(EDITED_GAME, editor->object, editor->rule) != 0) {
            editor->state.next = EDITOR_OBJECT_RULE;
            AdvanceSequenceCounter(&editor->state, 0);
            LoadEditorRecordControls(editor, 0);
            return;
        }
        editor->state.next = EDITOR_TOP;
        AdvanceSequenceCounter(&editor->state, 0);
        RefreshEditorObjectToolbar(editor, 1, 1, 0);
        if (IsSceneEnabled() != 0) {
            PlaySoundIfEnabled(editor->sound29E8, 0x168);
        }
        SelectFirstEditorTab(editor, NULL);
        return;
    case EDITOR_EDIT_CONDITION:
        editor->state.next = EDITOR_OBJECT_RULE;
        AdvanceSequenceCounter(&editor->state, 0);
        LoadEditorRecordControls(editor, 0);
        return;
    case EDITOR_EDIT_ACTION:
        editor->state.next = EDITOR_OBJECT_RULE;
        AdvanceSequenceCounter(&editor->state, 0);
        LoadEditorRecordControls(editor, 0);
        return;
    case EDITOR_EDIT_WIN_CONDITION:
        editor->state.next = EDITOR_WIN_GROUP;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenWinConditionGroupList(editor, 0);
        return;
    }
}

/* Ends the panel transition and clears both callbacks of `control`, then
 * steps its animation timer. */
void ResetEditorControlCallbacks(MicrogameEditor *editor, EditorControl *control) {
    editor->control.flags = (u8) (editor->control.flags & ~CONTROL_BUSY);
    control->onUpdate = gNoCallback;
    control->onFinish = gNoCallback;
    UpdateAnimationTimer(control->animation);
}
