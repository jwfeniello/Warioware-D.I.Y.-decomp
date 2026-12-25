#include "generated/member_callback.h"
typedef unsigned char u8;
typedef unsigned int u32;
#include "wwdiy/microgame_editor.h"
#include "wwdiy/microgame_engine.h"

/* Entries of gMicrogameEditorCallbacks. */
#define EDITOR_CB_CLEAR_FLAG 235 /* ClearFlagAndResetControl */

extern "C" {
extern MemberCallbackRecord gNoCallback;
extern MemberCallbackRecord gMicrogameEditorCallbacks[];
extern u8 *gSaveWriteRecord;  /* the game being edited */
void ShowButtonStateAndPlaySound(MicrogameEditor *, u32 button, int, int, int);
void RemoveEditorDrawnArea(MicrogameEditor *);
void RefreshEditorObjectToolbar(MicrogameEditor *, int, int, int);
void SetMotionReverse(void *control, int active), StartMotionDelay(void *control, int animation);
void SetEditorTallMapsShifted(MicrogameEditor *);
EditorPanel *GetEditorModePanel(MicrogameEditor *);
void SlideEditorControl_02203174(MicrogameEditor *, EditorPanel *, int);
void SlideEditorControl_022030bc(MicrogameEditor *, EditorPanel *, int);
void ReturnMessageBar(MicrogameEditor *);
void PlaySoundEffect(void *sound, int effect), StopSoundPlayer(void *sound, int);
void WriteRuleBits(void *bits, int bit, int width, int value);
int ReadRuleBits(void *bits, int bit, int width);
int ClampRuleValue(int value, int low, int high);
int CountRuleConditions(u8 *rule), CountRuleActions(u8 *rule);
void ClearEditorControlsDirtyFlag(MicrogameEditor *);
void PositionEditorPanel_0220421c(MicrogameEditor *, MemberCallbackRecord onFinish);
int GetEditorToolbarOffset(MicrogameEditor *);
void MoveDisplayObjectTo(EditorPanel *, int x, int y, int frames, int curve);
void PlayMotionWithCallback(EditorPanel *, int, MemberCallbackRecord onFinish);
void PositionSelectedObjectSlotMarker(MicrogameEditor *);
void InvalidateEditorListItems(MicrogameEditor *);
void ResetEditorIdleTimer(MicrogameEditor *);
}

/* The rule being edited, in the game. */
#define STORED_RULE \
    (*game + GAME_RULES + editor->object * (int)sizeof(SavedObjectRules) + \
     editor->rule * (int)sizeof(SavedRule))
/* Slot control i no longer accepts touches. */
#define DISABLE_SLOT(i) (editor->controlsEDB0[i].inputFlags &= ~CONTROL_ENABLED)

/* Press handler of Back and Cancel. On an area question it only removes the
 * area drawn. Otherwise it slides the open panel away, drops a condition or
 * action that was begun and not finished, and hides the buttons of the
 * question; StepBackEditorRuleWizard then opens the one before. */
extern "C" void PressEditorSetupBack(MicrogameEditor *editor, u32 button) {
    ShowButtonStateAndPlaySound(editor, button, 0, 1, 0);
    int state = editor->state.current;
    switch (state) {
    case EDITOR_START_AREA:
    case EDITOR_CONTACT_AREA:
    case EDITOR_JUMP_AREA:
    case EDITOR_ROAM_AREA:
        if (editor->motionPreview != 0) {
            RemoveEditorDrawnArea(editor);
            return;
        }
        break;
    }

    switch (state) {
    case EDITOR_TOP: {
        editor->chosenObject = -1;
        RefreshEditorObjectToolbar(editor, 0, 0, 0);
        SetMotionReverse(&editor->controls2AC8[TOOLBAR_CANCEL], 1);
        editor->control.flags |= CONTROL_BUSY;
        StartMotionDelay(&editor->control, 8);
        MemberCallbackRecord done = gMicrogameEditorCallbacks[EDITOR_CB_CLEAR_FLAG];
        done.encodedThisAdjustment -= 0x70;
        *(MemberCallbackRecord *)&editor->control.onFinish = done;
        break;
    }
    case EDITOR_RULE_ITEM:
    case EDITOR_WIN_CONDITION: {
        editor->control.flags |= CONTROL_BUSY;
        SetEditorTallMapsShifted(editor);
        EditorPanel *panel = GetEditorModePanel(editor);
        if (panel != 0)
            SlideEditorControl_02203174(editor, panel, 0);
        SetMotionReverse(&editor->controls2AC8[TOOLBAR_DELETE], 0);
        SetMotionReverse(&editor->controls2AC8[TOOLBAR_MOVE_UP], 0);
        SetMotionReverse(&editor->controls2AC8[TOOLBAR_MOVE_DOWN], 0);
        SetMotionReverse(&editor->controls2AC8[TOOLBAR_COPY], 0);
        ReturnMessageBar(editor);
        break;
    }
    case EDITOR_EDIT_CONDITION:
    case EDITOR_EDIT_ACTION:
    case EDITOR_EDIT_WIN_CONDITION: {
        editor->control.flags |= CONTROL_BUSY;
        EditorPanel *panel = GetEditorModePanel(editor);
        if (panel != 0)
            SlideEditorControl_02203174(editor, panel, 1);
        break;
    }
    default: {
        editor->control.flags |= CONTROL_BUSY;
        EditorPanel *panel = GetEditorModePanel(editor);
        if (panel != 0)
            SlideEditorControl_022030bc(editor, panel, 1);
        break;
    }
    }

    if (editor->state.current == EDITOR_TOP)
        PlaySoundEffect(editor->soundEffects, 6);
    StopSoundPlayer(editor->sound29E0, 0);

    /* Backing out of the first question of an item drops the item. */
    SavedCondition *condition = &editor->editingRule.conditions[editor->conditionIndex];
    SavedAction *action = &editor->editingRule.actions[editor->actionIndex];
    SavedWinCondition *winCondition = &editor->editingWinGroup.conditions[editor->conditionIndex];
    switch (editor->state.current) {
    case EDITOR_START_PLACE_KIND:
        WriteRuleBits(action, 0, 4, 0);
        editor->actionIndex--;
        break;
    case EDITOR_PICK_CONDITION:
        WriteRuleBits(condition, 0, 4, 0);
        editor->conditionIndex--;
        break;
    case EDITOR_PICK_ACTION:
        WriteRuleBits(action, 0, 4, 0);
        editor->actionIndex--;
        break;
    case EDITOR_PICK_WIN_CONDITION:
        WriteRuleBits(winCondition, 0, 4, 0);
        editor->conditionIndex--;
        break;
    }

    u8 *volatile *game = &gSaveWriteRecord; /* read again for each of the two calls */
    int conditions = CountRuleConditions(STORED_RULE), actions = CountRuleActions(STORED_RULE);
    switch (editor->state.current) {
    case EDITOR_START_ART:
    case EDITOR_RULE_ITEM:
        ClearEditorControlsDirtyFlag(editor);
        SetMotionReverse(&editor->controls2AC8[TOOLBAR_NEXT], 0);
        break;
    case EDITOR_PICK_CONDITION: {
        u8 newRule = editor->newRule;
        if ((newRule == 0 && editor->newItem == 0) || editor->conditionIndex < conditions) {
            if (newRule != 0 || editor->rule == 0) {
                ClearEditorControlsDirtyFlag(editor);
                SetMotionReverse(&editor->controls2AC8[TOOLBAR_NEXT], 0);
            }
        }
        break;
    }
    }

    switch (editor->state.current) {
    case EDITOR_START_ART:
        PositionEditorPanel_0220421c(editor, gNoCallback);
        DISABLE_SLOT(2);
        break;
    case EDITOR_PICK_CONDITION:
        PositionEditorPanel_0220421c(editor, gNoCallback);
        if ((editor->newRule == 0 && editor->newItem == 0) || editor->conditionIndex < conditions)
            DISABLE_SLOT(2);
        break;
    case EDITOR_PICK_ACTION: {
        PositionEditorPanel_0220421c(editor, gNoCallback);
        u8 newRule = editor->newRule;
        if ((newRule == 0 && editor->newItem == 0) || editor->actionIndex < actions) {
            if (newRule == 0)
                DISABLE_SLOT(2);
        }
        break;
    }
    case EDITOR_START_PLACE_KIND:
    case EDITOR_TAP_TARGET:
    case EDITOR_TIME_KIND:
    case EDITOR_CONTACT_KIND:
    case EDITOR_SWITCH_OBJECT:
    case EDITOR_ART_TEST:
    case EDITOR_OUTCOME_TEST:
    case EDITOR_TRAVEL_TYPE:
    case EDITOR_SWITCH_ACTION:
    case EDITOR_ART_ACTION:
    case EDITOR_SOUND_CATEGORY:
    case EDITOR_STAGE_EFFECT:
        PositionEditorPanel_0220421c(editor, gNoCallback);
        DISABLE_SLOT(1);
        break;
    case EDITOR_GO_START_KIND:
    case EDITOR_JUMP_KIND:
    case EDITOR_SWAP_OBJECT:
    case EDITOR_ROAM_STYLE:
    case EDITOR_TARGET_OBJECT:
        PositionEditorPanel_0220421c(editor, gNoCallback);
        DISABLE_SLOT(0);
        break;
    case EDITOR_START_POINT_OR_AREA:
    case EDITOR_START_OVERLAP:
    case EDITOR_START_POINT:
    case EDITOR_START_AREA:
    case EDITOR_START_ATTACH_POINT:
    case EDITOR_TIME:
    case EDITOR_TOUCH_SHAPE:
    case EDITOR_OVERLAP_SHAPE:
    case EDITOR_CONTACT_OBJECT:
    case EDITOR_CONTACT_AREA:
    case EDITOR_SWITCH_TEST:
    case EDITOR_ART_TEST_ART:
    case EDITOR_GO_START_POINT_OR_OBJECT:
    case EDITOR_GO_START_POINT:
    case EDITOR_GO_START_OBJECT:
    case EDITOR_GO_START_OBJECT_POINT:
    case EDITOR_GO_DIRECTION_KIND:
    case EDITOR_GO_TARGET_POINT:
    case EDITOR_GO_DIRECTION:
    case EDITOR_GO_SPEED:
    case EDITOR_JUMP_POINT_OR_AREA:
    case EDITOR_JUMP_OVERLAP:
    case EDITOR_JUMP_POINT:
    case EDITOR_JUMP_AREA:
    case EDITOR_JUMP_OBJECT_POINT:
    case EDITOR_ROAM_OVERLAP:
    case EDITOR_ROAM_AREA:
    case EDITOR_ROAM_SPEED:
    case EDITOR_TARGET_OBJECT_POINT:
    case EDITOR_TARGET_SPEED:
    case EDITOR_ART_ACTION_ART:
    case EDITOR_WIN_SWITCH_TEST:
        PositionEditorPanel_0220421c(editor, gNoCallback);
        break;
    case EDITOR_START_ART_PLAYBACK:
    case EDITOR_ART_ACTION_PLAYBACK:
    case EDITOR_EDIT_ACTION:
        PositionEditorPanel_0220421c(editor, gNoCallback);
        switch (ClampRuleValue(ReadRuleBits(action, RULE_KIND_BIT, 4), 0, 7)) {
        case ACTION_MOVE:
            if (ClampRuleValue(ReadRuleBits(action, ACTION_MOVE_MODE_BIT, 4), 0, 5) == MOVE_STOP)
                DISABLE_SLOT(0);
            break;
        case ACTION_LOSE:
            DISABLE_SLOT(1);
            break;
        }
        break;
    }

    switch (editor->state.current) {
    case EDITOR_START_CONFIRM:
    case EDITOR_EDIT_CONDITION:
    case EDITOR_EDIT_ACTION:
    case EDITOR_EDIT_WIN_CONDITION:
        SetMotionReverse(&editor->controls2AC8[TOOLBAR_CONFIRM_OK], 0);
        SetMotionReverse(&editor->controls2AC8[TOOLBAR_CONFIRM_WIDE], 0);
        SetMotionReverse(&editor->controls2AC8[TOOLBAR_SETUP_EXIT], 0);
        break;
    }
    switch (editor->state.current) {
    case EDITOR_START_ATTACH_OBJECT:
    case EDITOR_CONTACT_OBJECT:
    case EDITOR_SWITCH_OBJECT:
    case EDITOR_GO_START_OBJECT:
    case EDITOR_JUMP_OBJECT:
    case EDITOR_SWAP_OBJECT:
    case EDITOR_TARGET_OBJECT:
    case EDITOR_PICK_WIN_CONDITION:
        MoveDisplayObjectTo(&editor->objectInfoPanel, 256, GetEditorToolbarOffset(editor), 8, 4);
        PlayMotionWithCallback(&editor->objectInfoPanel, 0, gNoCallback);
        break;
    case EDITOR_RULE_ITEM:
        PositionSelectedObjectSlotMarker(editor);
        break;
    }
    switch (editor->state.current) {
    case EDITOR_START_CONFIRM:
    case EDITOR_RULE_ITEM:
    case EDITOR_EDIT_CONDITION:
    case EDITOR_EDIT_ACTION:
    case EDITOR_WIN_CONDITION:
    case EDITOR_EDIT_WIN_CONDITION:
        InvalidateEditorListItems(editor);
        break;
    }
    SetMotionReverse(&editor->sceneControlC84, 0);
    ResetEditorIdleTimer(editor);
}
