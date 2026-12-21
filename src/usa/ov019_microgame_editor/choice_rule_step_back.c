typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
#define NULL 0

extern EditorCallback gNoCallback;   /* the empty callback */
extern u8 gSaveManagerHigh[];
s32 IsObjectRuleSlotUsed(void *, s32, s32);
s32 IsSaveFlag2ClearOrEditLocked(void);
u32 JumpObjectMotionToEnd(void *);
void AdvanceStepSequence(EditorStateMachine *, s32);
void PlaySoundIfEnabled(void *, s32);
void StopSoundPlayer(void *, s32);
void ClearMotion(void *);
void SetControlVisibility(void *, s32);
void PlaceDisplayObject(void *, s16, s16);
void SelectEditorStageTab(MicrogameEditor *, void *);
void RefreshEditorObjectToolbar(MicrogameEditor *, s32, s32, s32);
void LoadEditorRecordControls(MicrogameEditor *, s32);
void LoadEditorChoiceGrid(MicrogameEditor *, s32);
void OpenEditorObjectChoice(MicrogameEditor *, s32);
void OpenWinConditionGroupList(MicrogameEditor *, s32);

/* The game being edited: the pointer at data_021cad24 + 0xB2C (CurrentGame).
 * The relocation names data_021cad24, so it is addressed from there. */
#define EDITED_GAME (*(void **)((u8 *)gSaveManagerHigh + 0xB2C))

/* Each state change below sets state.next and runs AdvanceStepSequence
 * at once, which switches to it. */

/* Closes the set-up panel `panel` of a condition, action or win condition
 * and returns to the grid of kinds it was picked from. */
void CancelEditorChoiceStep(MicrogameEditor *editor, EditorControl *panel) {
    s32 state;

    panel->onUpdate = gNoCallback;
    panel->onFinish = gNoCallback;
    SetControlVisibility(panel, 0);
    PlaceDisplayObject(panel, 0, 0);
    SetControlVisibility(&editor->listPanelA, 0);
    StopSoundPlayer(editor->sound29E0, 0);
    editor->controls2AC8[TOOLBAR_CONFIRM_WIDE].inputFlags = (u8) (editor->controls2AC8[TOOLBAR_CONFIRM_WIDE].inputFlags & ~CONTROL_ENABLED);
    JumpObjectMotionToEnd(&editor->controls2AC8[TOOLBAR_CONFIRM_WIDE]);
    state = editor->state.current;
    switch (state) {
    case EDITOR_EDIT_CONDITION:
        editor->state.next = EDITOR_PICK_CONDITION;
        AdvanceStepSequence(&editor->state, 0);
        LoadEditorChoiceGrid(editor, 0);
        return;
    case EDITOR_EDIT_ACTION:
        editor->state.next = EDITOR_PICK_ACTION;
        AdvanceStepSequence(&editor->state, 0);
        LoadEditorChoiceGrid(editor, 0);
        return;
    case EDITOR_EDIT_WIN_CONDITION:
        editor->state.next = EDITOR_PICK_WIN_CONDITION;
        AdvanceStepSequence(&editor->state, 0);
        OpenEditorObjectChoice(editor, 0);
        return;
    }
}

/* Closes `panel` and goes back one step: from state EDITOR_START_CONFIRM to
 * the rule list when the rule is in use, else to the top state (object
 * toolbar, first tab, and PlaySoundIfEnabled(sound29E8, 0x168) when the
 * scene is enabled); from a condition or action set-up to the rule list;
 * from a win-condition set-up to the win-condition groups. */
void BackOutOfEditorRuleStep(MicrogameEditor *editor, EditorControl *panel) {
    s32 state;

    panel->onUpdate = gNoCallback;
    panel->onFinish = gNoCallback;
    SetControlVisibility(panel, 0);
    PlaceDisplayObject(panel, 0, 0);
    SetControlVisibility(&editor->listPanelA, 0);
    StopSoundPlayer(editor->sound29E0, 0);
    state = editor->state.current;
    switch (state) {
    case EDITOR_START_CONFIRM:
        if (IsObjectRuleSlotUsed(EDITED_GAME, editor->object, editor->rule) != 0) {
            editor->state.next = EDITOR_OBJECT_RULE;
            AdvanceStepSequence(&editor->state, 0);
            LoadEditorRecordControls(editor, 0);
            return;
        }
        editor->state.next = EDITOR_TOP;
        AdvanceStepSequence(&editor->state, 0);
        RefreshEditorObjectToolbar(editor, 1, 1, 0);
        if (IsSaveFlag2ClearOrEditLocked() != 0) {
            PlaySoundIfEnabled(editor->sound29E8, 0x168);
        }
        SelectEditorStageTab(editor, NULL);
        return;
    case EDITOR_EDIT_CONDITION:
        editor->state.next = EDITOR_OBJECT_RULE;
        AdvanceStepSequence(&editor->state, 0);
        LoadEditorRecordControls(editor, 0);
        return;
    case EDITOR_EDIT_ACTION:
        editor->state.next = EDITOR_OBJECT_RULE;
        AdvanceStepSequence(&editor->state, 0);
        LoadEditorRecordControls(editor, 0);
        return;
    case EDITOR_EDIT_WIN_CONDITION:
        editor->state.next = EDITOR_WIN_GROUP;
        AdvanceStepSequence(&editor->state, 0);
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
    ClearMotion(control->animation);
}
