/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdvanceEditorRuleWizardState ov019_021ecc10_usa_editor_setup
#define AdvanceSequenceCounter target_02001c50
#define OpenEditorRowChoice target_021feafc
#define OpenEditorSetupConfirmation target_02202038
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
#define LoadEditorObjectPosition target_022008d0
#define LoadEditorChoiceGrid target_021fe0d0
#define OpenEditorObjectChoice target_021ffe5c
#define gNoCallback target_020bfc00
#define LoadEditorRegionBounds target_02201284
#define OpenEditorSpeedChoice target_02201d1c
#define JumpMotionToEnd target_0200d49c
#define LoadEditorRecordControls target_021fdb88
#define GetObjectArtFrameCount target_02031458
#define SetControlVisibility target_0200ea20
#define OpenEditorArtChoice target_0220044c
#define OpenEditorArtPlaybackChoice target_02200694
#define gScreens target_020c94f4
#define gSaveManagerHigh target_021cad24
#define IsSaveFlag2ClearOrEditLocked target_02039dbc
#define PlaySoundIfEnabled target_02005b84
#define StopSoundEffect target_02005bb0
#define StopSoundHandle_02005be0 target_02005be0
#define PlaceDisplayObject target_0200ef44
#define NNS_SndPlayerSetVolume target_0208c368
#define SetEditorPanelInputDisabled target_021e31d0
#define LoadEditorPanelTiles1400 target_021f7418
#define ShowConditionKindIcon target_021f7470
#define ShowActionKindIcon target_021f750c
#define DrawMoveModeIconSprite target_021f75ac
#define LoadEditorPanelTiles3700 target_021f76dc
#define OpenEditorTimeCondition target_0220197c
#define OpenEditorDirectionChoice target_02201c10
#define AskEditorAddAction target_02202ad0
#define OpenWinConditionGroupList target_02202c3c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/microgame_editor.h"

extern s32 gNoCallback;             /* the empty callback (two words) */
extern s32 gScreens;             /* background layer settings */
extern s32 gSaveManagerHigh;
s32 GetObjectArtFrameCount(s32, s32, s32);
s32 IsSaveFlag2ClearOrEditLocked(void);
u32 ReadRuleBits(s32, s32, s32);
u32 ClampUnsigned_021e389c(u32, u32, u32);
void AdvanceSequenceCounter(EditorStateMachine *, s32);
void PlaySoundIfEnabled(void *, s32);
void StopSoundEffect(void *, s32);
void StopSoundHandle_02005be0(void *, s32);
void JumpMotionToEnd(void *);
void SetControlVisibility(void *, s32);
void PlaceDisplayObject(EditorPanel *, s16, s16);
void NNS_SndPlayerSetVolume(u32 *, s8);
void SetEditorPanelInputDisabled(MicrogameEditor *, s32);
void LoadEditorPanelTiles1400(MicrogameEditor *);
void ShowConditionKindIcon(MicrogameEditor *);
void ShowActionKindIcon(MicrogameEditor *);
void DrawMoveModeIconSprite(MicrogameEditor *);
void LoadEditorPanelTiles3700(MicrogameEditor *);
void LoadEditorRecordControls(MicrogameEditor *, s32);
void LoadEditorChoiceGrid(MicrogameEditor *, s32);
void OpenEditorRowChoice(MicrogameEditor *, s32);
void OpenEditorObjectChoice(MicrogameEditor *, s32);
void OpenEditorArtChoice(MicrogameEditor *, s32);
void OpenEditorArtPlaybackChoice(MicrogameEditor *, s32);
void LoadEditorObjectPosition(MicrogameEditor *, s32);
void LoadEditorRegionBounds(MicrogameEditor *, s32);
void OpenEditorTimeCondition(MicrogameEditor *, s32);
void OpenEditorDirectionChoice(MicrogameEditor *, s32);
void OpenEditorSpeedChoice(MicrogameEditor *, s32);
void OpenEditorSetupConfirmation(MicrogameEditor *, s32);
void AskEditorAddAction(MicrogameEditor *);
void OpenWinConditionGroupList(MicrogameEditor *, s32);

/* A callback copied as two words. */
typedef struct { u32 first, second; } EditorPair;

/* The globals are declared as words and addressed through casts: declared
 * as byte arrays, the stores are scheduled differently. */

/* The game being edited (data_021cad24 + 0xB2C, CurrentGame). */
#define EDITED_GAME (*(s32 *)((u8 *)&gSaveManagerHigh + 0xB2C))
#define LAYER_SETTING_188 (*(s32 *)((u8 *)&gScreens + 0x188))
/* newRule, read unsigned as in the retail code. */
#define NEW_RULE (*(u8 *)&editor->newRule)

/* Runs when a step of the rule set-up wizard is confirmed; `panel` is the
 * panel that was used, except in state 29 (the "add an action?" prompt),
 * where only the panel input is enabled again. Clears the panel's
 * callbacks, hides it and puts it back at (0, 0), sets layer setting
 * 0x188 to 5, clears the onUpdate steps of panelF370, panelF7E8 and
 * examplePanel, hides listPanelA, stops sound29E0 and turns sound29E8 up to
 * full volume. Then it sets state.next to the following step, switches
 * to it and loads that step's panel:
 *   3-12: the start settings of rule 0 (art, option fields when the art
 *     has more than one frame, placement, position or area, timeline),
 *     ending in EDITOR_OBJECT_RULE with the record controls;
 *   EDITOR_PICK_CONDITION: by the kind picked (condition bits 0-3, 1-6)
 *     to states 15-27, which end in EDITOR_EDIT_CONDITION; it also shows
 *     the kind icon;
 *   EDITOR_EDIT_CONDITION: a new rule goes on to the prompt (29), then
 *     EDITOR_PICK_ACTION; a stored rule back to EDITOR_OBJECT_RULE;
 *   EDITOR_PICK_ACTION: by the action kind (bits 0-3, 1-6) to states
 *     31-62, which end in EDITOR_EDIT_ACTION, then EDITOR_OBJECT_RULE;
 *   EDITOR_PICK_WIN_CONDITION: state 67, EDITOR_EDIT_WIN_CONDITION and
 *     back to EDITOR_WIN_GROUP.
 * Where a step branches, it reads pickedValue or a field of the condition
 * or action being edited. */
void AdvanceEditorRuleWizardState(MicrogameEditor *editor, EditorPanel *panel) {
    s32 value;
    s32 value2;
    s32 value3;
    s32 value4;
    u32 state;
    u32 subKind;
    u32 bits8;
    u32 bits10;
    u32 directionMode;
    u32 bits8b;
    u32 bits12;
    u32 bits4;
    u32 placement;
    u32 kind;
    u32 actionKind;

    if (editor->state.current == EDITOR_ASK_ACTION) {
        SetEditorPanelInputDisabled(editor, 0);
    } else {
        *(EditorPair *)&panel->onUpdate = *(const EditorPair *)&gNoCallback;
        *(EditorPair *)&panel->onFinish = *(const EditorPair *)&gNoCallback;
        SetControlVisibility(panel, 0);
        PlaceDisplayObject(panel, 0, 0);
    }
    LAYER_SETTING_188 = 5;
    *(EditorPair *)&editor->panelF370.onUpdate = *(const EditorPair *)&gNoCallback;
    *(EditorPair *)&editor->panelF7E8.onUpdate = *(const EditorPair *)&gNoCallback;
    *(EditorPair *)&editor->examplePanel.onUpdate = *(const EditorPair *)&gNoCallback;
    SetControlVisibility(&editor->listPanelA, 0);
    StopSoundHandle_02005be0(editor->sound29E0, 0);
    NNS_SndPlayerSetVolume((u32 *) editor->sound29E8, 0x7F);
    state = editor->state.current;
    switch (state) {
    case EDITOR_START_ART:
        if (GetObjectArtFrameCount(EDITED_GAME, editor->object, editor->chosenArt) != 1) {
            editor->state.next = EDITOR_START_ART_PLAYBACK;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorArtPlaybackChoice(editor, 0);
            return;
        }
        /* one frame: falls through */
    case EDITOR_START_ART_PLAYBACK:
        editor->state.next = EDITOR_START_PLACE_KIND;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorRowChoice(editor, 0);
        LoadEditorPanelTiles3700(editor);
        return;
    case EDITOR_START_PLACE_KIND:
        placement = ClampUnsigned_021e389c(ReadRuleBits((editor->actionIndex * 0xC) + (s32) editor->editingRule.actions, 4, 3), 0U, 1U);
        switch (placement) {
        case 0:
            editor->state.next = EDITOR_START_POINT_OR_AREA;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorRowChoice(editor, 0);
            return;
        case 1:
            editor->state.next = EDITOR_START_ATTACH_OBJECT;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorObjectChoice(editor, 0);
            return;
        }
        break;
    case EDITOR_START_POINT_OR_AREA:
        value = editor->pickedValue;
        switch (value) {
        case 0:
            editor->state.next = EDITOR_START_POINT;
            AdvanceSequenceCounter(&editor->state, 0);
            LoadEditorObjectPosition(editor, 0);
            return;
        case 1:
            editor->state.next = EDITOR_START_OVERLAP;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorRowChoice(editor, 0);
            return;
        }
        break;
    case EDITOR_START_OVERLAP:
        editor->state.next = EDITOR_START_AREA;
        AdvanceSequenceCounter(&editor->state, 0);
        LoadEditorRegionBounds(editor, 0);
        return;
    case EDITOR_START_POINT:
        editor->state.next = EDITOR_START_CONFIRM;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorSetupConfirmation(editor, 0);
        return;
    case EDITOR_START_AREA:
        editor->state.next = EDITOR_START_CONFIRM;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorSetupConfirmation(editor, 0);
        return;
    case EDITOR_START_ATTACH_OBJECT:
        editor->state.next = EDITOR_START_ATTACH_POINT;
        AdvanceSequenceCounter(&editor->state, 0);
        LoadEditorObjectPosition(editor, 0);
        return;
    case EDITOR_START_ATTACH_POINT:
        editor->state.next = EDITOR_START_CONFIRM;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorSetupConfirmation(editor, 0);
        return;
    case EDITOR_START_CONFIRM:
        editor->state.next = EDITOR_OBJECT_RULE;
        AdvanceSequenceCounter(&editor->state, 0);
        LoadEditorRecordControls(editor, 0);
        return;
    case EDITOR_PICK_CONDITION:
        kind = ClampUnsigned_021e389c(ReadRuleBits((s32) ((u8 *)editor->editingRule.conditions + (editor->conditionIndex * 8)), 0, 4), 0U, 6U);
        switch (kind) {
        default:
            break;
        case 1:
            editor->state.next = EDITOR_TAP_TARGET;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorRowChoice(editor, 0);
            break;
        case 2:
            editor->state.next = EDITOR_TIME_KIND;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorRowChoice(editor, 0);
            break;
        case 3:
            editor->state.next = EDITOR_CONTACT_KIND;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorRowChoice(editor, 0);
            break;
        case 4:
            editor->state.next = EDITOR_SWITCH_OBJECT;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorObjectChoice(editor, 0);
            break;
        case 5:
            editor->state.next = EDITOR_ART_TEST;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorRowChoice(editor, 0);
            break;
        case 6:
            editor->state.next = EDITOR_OUTCOME_TEST;
            AdvanceSequenceCounter(&editor->state, 0);
            LoadEditorChoiceGrid(editor, 0);
            break;
        }
        ShowConditionKindIcon(editor);
        return;
    case EDITOR_TAP_TARGET:
        editor->state.next = EDITOR_EDIT_CONDITION;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorSetupConfirmation(editor, 0);
        return;
    case EDITOR_TIME:
    case EDITOR_CONTACT_OBJECT:
    case EDITOR_CONTACT_AREA:
    case EDITOR_SWITCH_TEST:
    case EDITOR_ART_TEST_ART:
    case EDITOR_OUTCOME_TEST:
        editor->state.next = EDITOR_EDIT_CONDITION;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorSetupConfirmation(editor, 0);
        return;
    case EDITOR_TIME_KIND:
        editor->state.next = EDITOR_TIME;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorTimeCondition(editor, 0);
        return;
    case EDITOR_CONTACT_KIND:
        value2 = editor->pickedValue;
        switch (value2) {
        case 0:
            editor->state.next = EDITOR_TOUCH_SHAPE;
            AdvanceSequenceCounter(&editor->state, 0);
            break;
        case 1:
            editor->state.next = EDITOR_OVERLAP_SHAPE;
            AdvanceSequenceCounter(&editor->state, 0);
            break;
        }
        OpenEditorRowChoice(editor, 0);
        return;
    case EDITOR_TOUCH_SHAPE:
    case EDITOR_OVERLAP_SHAPE:
        value3 = editor->pickedValue;
        switch (value3) {
        case 0:
            editor->state.next = EDITOR_CONTACT_OBJECT;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorObjectChoice(editor, 0);
            return;
        case 1:
            editor->state.next = EDITOR_CONTACT_AREA;
            AdvanceSequenceCounter(&editor->state, 0);
            LoadEditorRegionBounds(editor, 0);
            return;
        }
        break;
    case EDITOR_SWITCH_OBJECT:
        editor->state.next = EDITOR_SWITCH_TEST;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorRowChoice(editor, 0);
        return;
    case EDITOR_ART_TEST:
        value4 = editor->pickedValue;
        switch (value4) {
        case 0:
            editor->state.next = EDITOR_ART_TEST_ART;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorArtChoice(editor, 0);
            return;
        case 1:
            editor->state.next = EDITOR_EDIT_CONDITION;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorSetupConfirmation(editor, 0);
            return;
        }
        break;
    case EDITOR_EDIT_CONDITION:
        if (NEW_RULE != 0) {
            editor->state.next = EDITOR_ASK_ACTION;
            AdvanceSequenceCounter(&editor->state, 0);
            AskEditorAddAction(editor);
            StopSoundEffect(editor->sound29E8, 0x10);
            return;
        }
        editor->state.next = EDITOR_OBJECT_RULE;
        AdvanceSequenceCounter(&editor->state, 0);
        LoadEditorRecordControls(editor, 0);
        return;
    case EDITOR_ASK_ACTION:
        editor->state.next = EDITOR_PICK_ACTION;
        AdvanceSequenceCounter(&editor->state, 0);
        LoadEditorChoiceGrid(editor, 0);
        JumpMotionToEnd(editor->controlsEDB0[2].animation);
        JumpMotionToEnd(editor->controlsEDB0[1].animation);
        JumpMotionToEnd(editor->controlsEDB0[0].animation);
        LoadEditorPanelTiles1400(editor);
        if (IsSaveFlag2ClearOrEditLocked() == 0) {
            return;
        }
        PlaySoundIfEnabled(editor->sound29E8, 0x16D);
        return;
    case EDITOR_PICK_ACTION:
        actionKind = ClampUnsigned_021e389c(ReadRuleBits((editor->actionIndex * 0xC) + (s32) editor->editingRule.actions, 0, 4), 0U, 7U);
        switch (actionKind) {
        default:
            break;
        case 1:
            editor->state.next = EDITOR_TRAVEL_TYPE;
            AdvanceSequenceCounter(&editor->state, 0);
            LoadEditorChoiceGrid(editor, 0);
            break;
        case 2:
            editor->state.next = EDITOR_SWITCH_ACTION;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorRowChoice(editor, 0);
            break;
        case 3:
            editor->state.next = EDITOR_EDIT_ACTION;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorSetupConfirmation(editor, 0);
            break;
        case 4:
            editor->state.next = EDITOR_ART_ACTION;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorRowChoice(editor, 0);
            break;
        case 5:
            editor->state.next = EDITOR_SOUND_CATEGORY;
            AdvanceSequenceCounter(&editor->state, 0);
            LoadEditorChoiceGrid(editor, 0);
            break;
        case 6:
            editor->state.next = EDITOR_STAGE_EFFECT;
            AdvanceSequenceCounter(&editor->state, 0);
            LoadEditorChoiceGrid(editor, 0);
            break;
        }
        ShowActionKindIcon(editor);
        return;
    case EDITOR_TRAVEL_TYPE:
        subKind = ClampUnsigned_021e389c(ReadRuleBits((editor->actionIndex * 0xC) + (s32) editor->editingRule.actions, 4, 4), 0U, 5U);
        switch (subKind) {
        default:
            break;
        case 0:
            editor->state.next = EDITOR_GO_START_KIND;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorRowChoice(editor, 0);
            break;
        case 1:
            editor->state.next = EDITOR_EDIT_ACTION;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorSetupConfirmation(editor, 0);
            break;
        case 2:
            editor->state.next = EDITOR_JUMP_KIND;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorRowChoice(editor, 0);
            break;
        case 3:
            editor->state.next = EDITOR_SWAP_OBJECT;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorObjectChoice(editor, 0);
            break;
        case 4:
            editor->state.next = EDITOR_ROAM_STYLE;
            AdvanceSequenceCounter(&editor->state, 0);
            LoadEditorChoiceGrid(editor, 0);
            break;
        case 5:
            editor->state.next = EDITOR_TARGET_OBJECT;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorObjectChoice(editor, 0);
            break;
        }
        DrawMoveModeIconSprite(editor);
        return;
    case EDITOR_GO_START_KIND:
        bits8 = ClampUnsigned_021e389c(ReadRuleBits((editor->actionIndex * 0xC) + (s32) editor->editingRule.actions, 8, 2), 0U, 1U);
        switch (bits8) {
        case 0:
            editor->state.next = EDITOR_GO_DIRECTION_KIND;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorRowChoice(editor, 0);
            return;
        case 1:
            editor->state.next = EDITOR_GO_START_POINT_OR_OBJECT;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorRowChoice(editor, 0);
            return;
        }
        break;
    case EDITOR_GO_START_POINT_OR_OBJECT:
        bits10 = ClampUnsigned_021e389c(ReadRuleBits((editor->actionIndex * 0xC) + (s32) editor->editingRule.actions, 0xA, 2), 0U, 1U);
        switch (bits10) {
        case 0:
            editor->state.next = EDITOR_GO_START_POINT;
            AdvanceSequenceCounter(&editor->state, 0);
            LoadEditorObjectPosition(editor, 0);
            return;
        case 1:
            editor->state.next = EDITOR_GO_START_OBJECT;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorObjectChoice(editor, 0);
            return;
        }
        break;
    case EDITOR_GO_START_POINT:
        editor->state.next = EDITOR_GO_DIRECTION_KIND;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorRowChoice(editor, 0);
        return;
    case EDITOR_GO_START_OBJECT:
        editor->state.next = EDITOR_GO_START_OBJECT_POINT;
        AdvanceSequenceCounter(&editor->state, 0);
        LoadEditorObjectPosition(editor, 0);
        return;
    case EDITOR_GO_START_OBJECT_POINT:
        editor->state.next = EDITOR_GO_DIRECTION_KIND;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorRowChoice(editor, 0);
        return;
    case EDITOR_GO_DIRECTION_KIND:
        directionMode = ClampUnsigned_021e389c(ReadRuleBits((editor->actionIndex * 0xC) + (s32) editor->editingRule.actions, 0x24, 2), 0U, 2U);
        switch (directionMode) {
        case 0:
            editor->state.next = EDITOR_GO_DIRECTION;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorDirectionChoice(editor, 0);
            return;
        case 1:
            editor->state.next = EDITOR_GO_SPEED;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorSpeedChoice(editor, 0);
            return;
        case 2:
            editor->state.next = EDITOR_GO_TARGET_POINT;
            AdvanceSequenceCounter(&editor->state, 0);
            LoadEditorObjectPosition(editor, 0);
            return;
        }
        break;
    case EDITOR_GO_TARGET_POINT:
    case EDITOR_GO_DIRECTION:
        editor->state.next = EDITOR_GO_SPEED;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorSpeedChoice(editor, 0);
        return;
    case EDITOR_GO_SPEED:
        editor->state.next = EDITOR_EDIT_ACTION;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorSetupConfirmation(editor, 0);
        return;
    case EDITOR_JUMP_KIND:
        bits8b = ClampUnsigned_021e389c(ReadRuleBits((editor->actionIndex * 0xC) + (s32) editor->editingRule.actions, 8, 4), 0U, 1U);
        switch (bits8b) {
        case 0:
            editor->state.next = EDITOR_JUMP_POINT_OR_AREA;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorRowChoice(editor, 0);
            return;
        case 1:
            editor->state.next = EDITOR_JUMP_OBJECT;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorObjectChoice(editor, 0);
            return;
        }
        break;
    case EDITOR_JUMP_POINT_OR_AREA:
        bits12 = ClampUnsigned_021e389c(ReadRuleBits((editor->actionIndex * 0xC) + (s32) editor->editingRule.actions, 0xC, 3), 0U, 1U);
        switch (bits12) {
        case 0:
            editor->state.next = EDITOR_JUMP_POINT;
            AdvanceSequenceCounter(&editor->state, 0);
            LoadEditorObjectPosition(editor, 0);
            return;
        case 1:
            editor->state.next = EDITOR_JUMP_OVERLAP;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorRowChoice(editor, 0);
            return;
        }
        break;
    case EDITOR_JUMP_OVERLAP:
        editor->state.next = EDITOR_JUMP_AREA;
        AdvanceSequenceCounter(&editor->state, 0);
        LoadEditorRegionBounds(editor, 0);
        return;
    case EDITOR_JUMP_POINT:
    case EDITOR_JUMP_AREA:
    case EDITOR_JUMP_OBJECT_POINT:
    case EDITOR_SWAP_OBJECT:
        editor->state.next = EDITOR_EDIT_ACTION;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorSetupConfirmation(editor, 0);
        return;
    case EDITOR_JUMP_OBJECT:
        editor->state.next = EDITOR_JUMP_OBJECT_POINT;
        AdvanceSequenceCounter(&editor->state, 0);
        LoadEditorObjectPosition(editor, 0);
        return;
    case EDITOR_ROAM_STYLE:
        editor->state.next = EDITOR_ROAM_OVERLAP;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorRowChoice(editor, 0);
        return;
    case EDITOR_ROAM_OVERLAP:
        editor->state.next = EDITOR_ROAM_AREA;
        AdvanceSequenceCounter(&editor->state, 0);
        LoadEditorRegionBounds(editor, 0);
        return;
    case EDITOR_ROAM_AREA:
        editor->state.next = EDITOR_ROAM_SPEED;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorSpeedChoice(editor, 0);
        return;
    case EDITOR_ROAM_SPEED:
        editor->state.next = EDITOR_EDIT_ACTION;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorSetupConfirmation(editor, 0);
        return;
    case EDITOR_TARGET_OBJECT:
        editor->state.next = EDITOR_TARGET_OBJECT_POINT;
        AdvanceSequenceCounter(&editor->state, 0);
        LoadEditorObjectPosition(editor, 0);
        return;
    case EDITOR_TARGET_OBJECT_POINT:
        editor->state.next = EDITOR_TARGET_SPEED;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorSpeedChoice(editor, 0);
        return;
    case EDITOR_TARGET_SPEED:
        editor->state.next = EDITOR_EDIT_ACTION;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorSetupConfirmation(editor, 0);
        return;
    case EDITOR_SWITCH_ACTION:
        editor->state.next = EDITOR_EDIT_ACTION;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorSetupConfirmation(editor, 0);
        return;
    case EDITOR_ART_ACTION:
        bits4 = ClampUnsigned_021e389c(ReadRuleBits((editor->actionIndex * 0xC) + (s32) editor->editingRule.actions, 4, 8), 0U, 1U);
        switch (bits4) {
        case 0:
            editor->state.next = EDITOR_ART_ACTION_ART;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorArtChoice(editor, 0);
            return;
        case 1:
            editor->state.next = EDITOR_EDIT_ACTION;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorSetupConfirmation(editor, 0);
            return;
        }
        break;
    case EDITOR_ART_ACTION_ART:
        if (GetObjectArtFrameCount(EDITED_GAME, editor->object, editor->chosenArt) != 1) {
            editor->state.next = EDITOR_ART_ACTION_PLAYBACK;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorArtPlaybackChoice(editor, 0);
            return;
        }
        /* one frame: falls through */
    case EDITOR_ART_ACTION_PLAYBACK:
        editor->state.next = EDITOR_EDIT_ACTION;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorSetupConfirmation(editor, 0);
        return;
    case EDITOR_SOUND_CATEGORY:
        editor->state.next = EDITOR_SOUND;
        AdvanceSequenceCounter(&editor->state, 0);
        LoadEditorChoiceGrid(editor, 0);
        return;
    case EDITOR_SOUND:
        editor->state.next = EDITOR_EDIT_ACTION;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorSetupConfirmation(editor, 0);
        return;
    case EDITOR_STAGE_EFFECT:
        editor->state.next = EDITOR_EDIT_ACTION;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorSetupConfirmation(editor, 0);
        return;
    case EDITOR_EDIT_ACTION:
        editor->state.next = EDITOR_OBJECT_RULE;
        AdvanceSequenceCounter(&editor->state, 0);
        LoadEditorRecordControls(editor, 0);
        return;
    case EDITOR_PICK_WIN_CONDITION:
        editor->state.next = EDITOR_WIN_SWITCH_TEST;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorRowChoice(editor, 0);
        return;
    case EDITOR_WIN_SWITCH_TEST:
        editor->state.next = EDITOR_EDIT_WIN_CONDITION;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorSetupConfirmation(editor, 0);
        return;
    case EDITOR_EDIT_WIN_CONDITION:
        editor->state.next = EDITOR_WIN_GROUP;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenWinConditionGroupList(editor, 0);
        return;
        return;
    }
}
