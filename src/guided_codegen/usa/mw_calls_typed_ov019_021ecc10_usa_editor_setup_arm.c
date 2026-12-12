/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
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
#define ClearFlagAndRefresh_0200d49c target_0200d49c
#define LoadEditorRecordControls target_021fdb88
#define GetObjectArtFrameCount target_02031458
#define SetControlVisibility target_0200ea20
#define OpenEditorArtChoice target_0220044c
#define OpenEditorArtPlaybackChoice target_02200694
#define gScreens target_020c94f4
#define gSaveManagerHigh target_021cad24
#define IsSceneEnabled target_02039dbc
#define PlaySoundIfEnabled target_02005b84
#define PlaySoundEffectAlt target_02005bb0
#define StopSoundHandle_02005be0 target_02005be0
#define SetControlPositionAndRefresh target_0200ef44
#define NNS_SndPlayerSetVolume target_0208c368
#define SetEditorPanelInputDisabled target_021e31d0
#define LoadEditorPanelTiles1400 target_021f7418
#define ShowConditionKindIcon target_021f7470
#define ShowActionKindIcon target_021f750c
#define DrawMoveModeIconSprite target_021f75ac
#define LoadEditorPanelTiles3700 target_021f76dc
#define OpenEditorTimeCondition target_0220197c
#define OpenEditorDirectionChoice target_02201c10
#define ConfigureSelectionPrompt_02202ad0 target_02202ad0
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
s32 IsSceneEnabled(void);
u32 ReadRuleBits(s32, s32, s32);
u32 ClampUnsigned_021e389c(u32, u32, u32);
void AdvanceSequenceCounter(EditorStateMachine *, s32);
void PlaySoundIfEnabled(void *, s32);
void PlaySoundEffectAlt(void *, s32);
void StopSoundHandle_02005be0(void *, s32);
void ClearFlagAndRefresh_0200d49c(void *);
void SetControlVisibility(void *, s32);
void SetControlPositionAndRefresh(EditorPanel *, s16, s16);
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
void ConfigureSelectionPrompt_02202ad0(MicrogameEditor *);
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

    if (editor->state.current == 29) {
        SetEditorPanelInputDisabled(editor, 0);
    } else {
        *(EditorPair *)&panel->onUpdate = *(const EditorPair *)&gNoCallback;
        *(EditorPair *)&panel->onFinish = *(const EditorPair *)&gNoCallback;
        SetControlVisibility(panel, 0);
        SetControlPositionAndRefresh(panel, 0, 0);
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
    case 3:
        if (GetObjectArtFrameCount(EDITED_GAME, editor->object, editor->chosenArt) != 1) {
            editor->state.next = 4;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorArtPlaybackChoice(editor, 0);
            return;
        }
        /* one frame: falls through */
    case 4:
        editor->state.next = 5;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorRowChoice(editor, 0);
        LoadEditorPanelTiles3700(editor);
        return;
    case 5:
        placement = ClampUnsigned_021e389c(ReadRuleBits((editor->actionIndex * 0xC) + (s32) editor->editingRule.actions, 4, 3), 0U, 1U);
        switch (placement) {
        case 0:
            editor->state.next = 6;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorRowChoice(editor, 0);
            return;
        case 1:
            editor->state.next = 10;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorObjectChoice(editor, 0);
            return;
        }
        break;
    case 6:
        value = editor->pickedValue;
        switch (value) {
        case 0:
            editor->state.next = 8;
            AdvanceSequenceCounter(&editor->state, 0);
            LoadEditorObjectPosition(editor, 0);
            return;
        case 1:
            editor->state.next = 7;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorRowChoice(editor, 0);
            return;
        }
        break;
    case 7:
        editor->state.next = 9;
        AdvanceSequenceCounter(&editor->state, 0);
        LoadEditorRegionBounds(editor, 0);
        return;
    case 8:
        editor->state.next = 12;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorSetupConfirmation(editor, 0);
        return;
    case 9:
        editor->state.next = 12;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorSetupConfirmation(editor, 0);
        return;
    case 10:
        editor->state.next = 11;
        AdvanceSequenceCounter(&editor->state, 0);
        LoadEditorObjectPosition(editor, 0);
        return;
    case 11:
        editor->state.next = 12;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorSetupConfirmation(editor, 0);
        return;
    case 12:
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
            editor->state.next = 15;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorRowChoice(editor, 0);
            break;
        case 2:
            editor->state.next = 16;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorRowChoice(editor, 0);
            break;
        case 3:
            editor->state.next = 18;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorRowChoice(editor, 0);
            break;
        case 4:
            editor->state.next = 23;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorObjectChoice(editor, 0);
            break;
        case 5:
            editor->state.next = 25;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorRowChoice(editor, 0);
            break;
        case 6:
            editor->state.next = 27;
            AdvanceSequenceCounter(&editor->state, 0);
            LoadEditorChoiceGrid(editor, 0);
            break;
        }
        ShowConditionKindIcon(editor);
        return;
    case 15:
        editor->state.next = EDITOR_EDIT_CONDITION;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorSetupConfirmation(editor, 0);
        return;
    case 17:
    case 21:
    case 22:
    case 24:
    case 26:
    case 27:
        editor->state.next = EDITOR_EDIT_CONDITION;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorSetupConfirmation(editor, 0);
        return;
    case 16:
        editor->state.next = 17;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorTimeCondition(editor, 0);
        return;
    case 18:
        value2 = editor->pickedValue;
        switch (value2) {
        case 0:
            editor->state.next = 19;
            AdvanceSequenceCounter(&editor->state, 0);
            break;
        case 1:
            editor->state.next = 20;
            AdvanceSequenceCounter(&editor->state, 0);
            break;
        }
        OpenEditorRowChoice(editor, 0);
        return;
    case 19:
    case 20:
        value3 = editor->pickedValue;
        switch (value3) {
        case 0:
            editor->state.next = 21;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorObjectChoice(editor, 0);
            return;
        case 1:
            editor->state.next = 22;
            AdvanceSequenceCounter(&editor->state, 0);
            LoadEditorRegionBounds(editor, 0);
            return;
        }
        break;
    case 23:
        editor->state.next = 24;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorRowChoice(editor, 0);
        return;
    case 25:
        value4 = editor->pickedValue;
        switch (value4) {
        case 0:
            editor->state.next = 26;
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
            editor->state.next = 29;
            AdvanceSequenceCounter(&editor->state, 0);
            ConfigureSelectionPrompt_02202ad0(editor);
            PlaySoundEffectAlt(editor->sound29E8, 0x10);
            return;
        }
        editor->state.next = EDITOR_OBJECT_RULE;
        AdvanceSequenceCounter(&editor->state, 0);
        LoadEditorRecordControls(editor, 0);
        return;
    case 29:
        editor->state.next = EDITOR_PICK_ACTION;
        AdvanceSequenceCounter(&editor->state, 0);
        LoadEditorChoiceGrid(editor, 0);
        ClearFlagAndRefresh_0200d49c(editor->controlsEDB0[2].animation);
        ClearFlagAndRefresh_0200d49c(editor->controlsEDB0[1].animation);
        ClearFlagAndRefresh_0200d49c(editor->controlsEDB0[0].animation);
        LoadEditorPanelTiles1400(editor);
        if (IsSceneEnabled() == 0) {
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
            editor->state.next = 31;
            AdvanceSequenceCounter(&editor->state, 0);
            LoadEditorChoiceGrid(editor, 0);
            break;
        case 2:
            editor->state.next = 56;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorRowChoice(editor, 0);
            break;
        case 3:
            editor->state.next = EDITOR_EDIT_ACTION;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorSetupConfirmation(editor, 0);
            break;
        case 4:
            editor->state.next = 57;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorRowChoice(editor, 0);
            break;
        case 5:
            editor->state.next = 60;
            AdvanceSequenceCounter(&editor->state, 0);
            LoadEditorChoiceGrid(editor, 0);
            break;
        case 6:
            editor->state.next = 62;
            AdvanceSequenceCounter(&editor->state, 0);
            LoadEditorChoiceGrid(editor, 0);
            break;
        }
        ShowActionKindIcon(editor);
        return;
    case 31:
        subKind = ClampUnsigned_021e389c(ReadRuleBits((editor->actionIndex * 0xC) + (s32) editor->editingRule.actions, 4, 4), 0U, 5U);
        switch (subKind) {
        default:
            break;
        case 0:
            editor->state.next = 32;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorRowChoice(editor, 0);
            break;
        case 1:
            editor->state.next = EDITOR_EDIT_ACTION;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorSetupConfirmation(editor, 0);
            break;
        case 2:
            editor->state.next = 41;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorRowChoice(editor, 0);
            break;
        case 3:
            editor->state.next = 48;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorObjectChoice(editor, 0);
            break;
        case 4:
            editor->state.next = 49;
            AdvanceSequenceCounter(&editor->state, 0);
            LoadEditorChoiceGrid(editor, 0);
            break;
        case 5:
            editor->state.next = 53;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorObjectChoice(editor, 0);
            break;
        }
        DrawMoveModeIconSprite(editor);
        return;
    case 32:
        bits8 = ClampUnsigned_021e389c(ReadRuleBits((editor->actionIndex * 0xC) + (s32) editor->editingRule.actions, 8, 2), 0U, 1U);
        switch (bits8) {
        case 0:
            editor->state.next = 37;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorRowChoice(editor, 0);
            return;
        case 1:
            editor->state.next = 33;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorRowChoice(editor, 0);
            return;
        }
        break;
    case 33:
        bits10 = ClampUnsigned_021e389c(ReadRuleBits((editor->actionIndex * 0xC) + (s32) editor->editingRule.actions, 0xA, 2), 0U, 1U);
        switch (bits10) {
        case 0:
            editor->state.next = 34;
            AdvanceSequenceCounter(&editor->state, 0);
            LoadEditorObjectPosition(editor, 0);
            return;
        case 1:
            editor->state.next = 35;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorObjectChoice(editor, 0);
            return;
        }
        break;
    case 34:
        editor->state.next = 37;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorRowChoice(editor, 0);
        return;
    case 35:
        editor->state.next = 36;
        AdvanceSequenceCounter(&editor->state, 0);
        LoadEditorObjectPosition(editor, 0);
        return;
    case 36:
        editor->state.next = 37;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorRowChoice(editor, 0);
        return;
    case 37:
        directionMode = ClampUnsigned_021e389c(ReadRuleBits((editor->actionIndex * 0xC) + (s32) editor->editingRule.actions, 0x24, 2), 0U, 2U);
        switch (directionMode) {
        case 0:
            editor->state.next = 39;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorDirectionChoice(editor, 0);
            return;
        case 1:
            editor->state.next = 40;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorSpeedChoice(editor, 0);
            return;
        case 2:
            editor->state.next = 38;
            AdvanceSequenceCounter(&editor->state, 0);
            LoadEditorObjectPosition(editor, 0);
            return;
        }
        break;
    case 38:
    case 39:
        editor->state.next = 40;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorSpeedChoice(editor, 0);
        return;
    case 40:
        editor->state.next = EDITOR_EDIT_ACTION;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorSetupConfirmation(editor, 0);
        return;
    case 41:
        bits8b = ClampUnsigned_021e389c(ReadRuleBits((editor->actionIndex * 0xC) + (s32) editor->editingRule.actions, 8, 4), 0U, 1U);
        switch (bits8b) {
        case 0:
            editor->state.next = 42;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorRowChoice(editor, 0);
            return;
        case 1:
            editor->state.next = 46;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorObjectChoice(editor, 0);
            return;
        }
        break;
    case 42:
        bits12 = ClampUnsigned_021e389c(ReadRuleBits((editor->actionIndex * 0xC) + (s32) editor->editingRule.actions, 0xC, 3), 0U, 1U);
        switch (bits12) {
        case 0:
            editor->state.next = 44;
            AdvanceSequenceCounter(&editor->state, 0);
            LoadEditorObjectPosition(editor, 0);
            return;
        case 1:
            editor->state.next = 43;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorRowChoice(editor, 0);
            return;
        }
        break;
    case 43:
        editor->state.next = 45;
        AdvanceSequenceCounter(&editor->state, 0);
        LoadEditorRegionBounds(editor, 0);
        return;
    case 44:
    case 45:
    case 47:
    case 48:
        editor->state.next = EDITOR_EDIT_ACTION;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorSetupConfirmation(editor, 0);
        return;
    case 46:
        editor->state.next = 47;
        AdvanceSequenceCounter(&editor->state, 0);
        LoadEditorObjectPosition(editor, 0);
        return;
    case 49:
        editor->state.next = 50;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorRowChoice(editor, 0);
        return;
    case 50:
        editor->state.next = 51;
        AdvanceSequenceCounter(&editor->state, 0);
        LoadEditorRegionBounds(editor, 0);
        return;
    case 51:
        editor->state.next = 52;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorSpeedChoice(editor, 0);
        return;
    case 52:
        editor->state.next = EDITOR_EDIT_ACTION;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorSetupConfirmation(editor, 0);
        return;
    case 53:
        editor->state.next = 54;
        AdvanceSequenceCounter(&editor->state, 0);
        LoadEditorObjectPosition(editor, 0);
        return;
    case 54:
        editor->state.next = 55;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorSpeedChoice(editor, 0);
        return;
    case 55:
        editor->state.next = EDITOR_EDIT_ACTION;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorSetupConfirmation(editor, 0);
        return;
    case 56:
        editor->state.next = EDITOR_EDIT_ACTION;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorSetupConfirmation(editor, 0);
        return;
    case 57:
        bits4 = ClampUnsigned_021e389c(ReadRuleBits((editor->actionIndex * 0xC) + (s32) editor->editingRule.actions, 4, 8), 0U, 1U);
        switch (bits4) {
        case 0:
            editor->state.next = 58;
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
    case 58:
        if (GetObjectArtFrameCount(EDITED_GAME, editor->object, editor->chosenArt) != 1) {
            editor->state.next = 59;
            AdvanceSequenceCounter(&editor->state, 0);
            OpenEditorArtPlaybackChoice(editor, 0);
            return;
        }
        /* one frame: falls through */
    case 59:
        editor->state.next = EDITOR_EDIT_ACTION;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorSetupConfirmation(editor, 0);
        return;
    case 60:
        editor->state.next = 61;
        AdvanceSequenceCounter(&editor->state, 0);
        LoadEditorChoiceGrid(editor, 0);
        return;
    case 61:
        editor->state.next = EDITOR_EDIT_ACTION;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorSetupConfirmation(editor, 0);
        return;
    case 62:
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
        editor->state.next = 67;
        AdvanceSequenceCounter(&editor->state, 0);
        OpenEditorRowChoice(editor, 0);
        return;
    case 67:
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
