/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenEditorModePanel ov019_021ec05c_usa_OpenEditorModePanel
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
#define WriteRuleBits target_0202d610
#define AdvanceSequenceCounter target_02001c50
#define ReadSignedRuleBits target_0202d6f8
#define LoadEditingRule target_021fd4e8
#define gNoCallback target_020bfc00
#define PlaySoundIfEnabled target_02005b84
#define IsSaveFlag2ClearOrEditLocked target_02039dbc
#define gMicrogameEditorCallbacks target_0220b5e0
#define SetControlVisibility target_0200ea20
#define gEditLock target_021a2c24
#define GetMessageString target_0200c3cc
#define IsObjectRuleSlotUsed target_02030a34
#define gMessageBank target_021a2760
#define LoadEditorRowTilesNext target_021f7370
#define LoadEditorPanelTiles1180 target_021f73c0
#define OpenEditorListPanel target_021fde10
#define LoadEditorChoiceGrid target_021fe0d0
#define OpenEditorObjectChoice target_021ffe5c
#define StopSoundHandle_02005be0 target_02005be0
#define ExpandTextMarkers target_0200c084
#define SetMessageArg target_0200c250
#define JumpObjectMotionForward target_0200e4a4
#define PlaceDisplayObjectAt target_0200ef78
#define CountWinConditions target_0202de9c
#define IsWinConditionGroupUsed target_02030ad8
#define GetObjectName target_02030f94
#define ShowPromptChoice2 target_02038290
#define SizePromptToText target_020388fc
#define gSaveWriteRecord target_021cb850
#define DrawObjectRuleList target_021f6a54
#define LoadEditorPanelTiles1400 target_021f7418
#define LoadEditorPanelTiles3480 target_021f7684
#define LoadEditorRowTilesOffset30 target_021f77a8
#define LoadEditorModePanelTilemapA target_021f7d38
#define RefreshObjectSlotEditButtons target_021fab54
#define OpenEditorArtChoice target_0220044c
#define ShowSlidingEditorControl_02203498 target_02203498
#define ShowEditorModeButtons target_02203680
#define SetEditorInputMode2 target_02204418
#define IsFirstEmptyConditionItem target_02206328
#define IsFirstEmptyActionItem target_02206380
#define IsNewRuleLocked target_022063dc
/* NAMES END */
#include "generated/member_callback.h"
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef int s32;
typedef unsigned u32;
#include "wwdiy/microgame_editor.h"
extern "C" {
extern MemberCallbackRecord gNoCallback, gMicrogameEditorCallbacks[];
int AdvanceSequenceCounter(u8 *, int);
int PlaySoundIfEnabled(u8 *, int);
int StopSoundHandle_02005be0(u8 *, int);
int ExpandTextMarkers(u8 *, int);
int SetMessageArg(u8 *, int, int);
int GetMessageString(void *, int);
int JumpObjectMotionForward(u8 *);
int SetControlVisibility(u8 *, int);
int PlaceDisplayObjectAt(u8 *, u8 *);
int WriteRuleBits(u8 *, int, int, int);
int ReadRuleBits(u8 *, int, int);
int ReadSignedRuleBits(u8 *, int, int);
int CountWinConditions(u8 *);
int IsObjectRuleSlotUsed(u8 *, int, int);
int IsWinConditionGroupUsed(u8 *, int);
int GetObjectName(u8 *, int);
void ShowPromptChoice2(u8 *, int, MemberCallbackRecord, MemberCallbackRecord,
                     MemberCallbackRecord, MemberCallbackRecord,
                     MemberCallbackRecord);
int SizePromptToText(u8 *, u8 *, int, int, int, int, int, int);
int IsSaveFlag2ClearOrEditLocked();
extern int gMessageBank;
extern int gEditLock;
extern u8 *gSaveWriteRecord;
int ClampUnsigned_021e389c(int, int, int);
int DrawObjectRuleList(u8 *);
int LoadEditorRowTilesNext(u8 *);
int LoadEditorPanelTiles1180(u8 *);
int LoadEditorPanelTiles1400(u8 *);
int LoadEditorPanelTiles3480(u8 *);
int LoadEditorRowTilesOffset30(u8 *);
int LoadEditorModePanelTilemapA(u8 *);
int RefreshObjectSlotEditButtons(u8 *);
int LoadEditingRule(u8 *);
int OpenEditorListPanel(u8 *, int);
int LoadEditorChoiceGrid(u8 *, int);
int OpenEditorObjectChoice(u8 *, int);
int OpenEditorArtChoice(u8 *, int);
int ShowSlidingEditorControl_02203498(u8 *, u8 *, int, int);
int ShowEditorModeButtons(u8 *);
int SetEditorInputMode2(u8 *);
int IsFirstEmptyConditionItem(u8 *, int);
int IsFirstEmptyActionItem(u8 *, int);
int IsNewRuleLocked(u8 *);
}
/* The editing fields of MicrogameEditor (0x2B730-0x2B80B), seen from
 * editor + 0x2B000 as in CommitEditorActionChanges. Names follow
 * wwdiy/microgame_editor.h. */
struct EditorModeState {
  u8 gap177968[1840];
  s32 state;                /* 0x2B730 state.current */
  s32 nextState;            /* 0x2B734 state.next */
  u8 gap178024[48];
  s32 object;               /* 0x2B768 */
  s32 rule;                 /* 0x2B76C */
  u8 gap178152[120];        /* 0x2B770 editingRule */
  s32 conditionIndex;       /* 0x2B7E8 */
  s32 actionIndex;          /* 0x2B7EC */
  s8 newRule;               /* 0x2B7F0 */
  s8 newItem;               /* 0x2B7F1 */
  s8 actionChanged;         /* 0x2B7F2 */
  u8 editingCondition;      /* 0x2B7F3 */
  u32 previewArt;           /* 0x2B7F4 */
  u32 option;               /* 0x2B7F8 */
  u32 artSpeed;             /* 0x2B7FC */
  s16 startX;               /* 0x2B800 savedArea[0] */
  s16 startY;               /* 0x2B802 savedArea[1] */
  u8 gap178184[4];
  s32 item;                 /* 0x2B808 */
};
#define ED ((EditorModeState *)(editor + 0x2b000))

/* Byte addresses of scene members; the function addresses the scene
 * through a byte pointer. */
#define AT(member) (editor + OFFSET_OF(MicrogameEditor, member))
/* A condition or action of editingRule, as bits for ReadRuleBits. */
#define CONDITION_BITS(i) (AT(editingRule.conditions) + (i) * 8)
#define ACTION_BITS(i) (AT(editingRule.actions) + (i) * 12)
/* Bits of a condition (52) or action (68) holding its 2-bit lock state:
 * 1 (disabled) is turned into 2 when a lesson opens the item. */
#define CONDITION_LOCK_BIT 0x34
#define ACTION_LOCK_BIT 0x44
#define LOCK_DISABLED 1
#define LOCK_OPEN 2
/* Rule 0 of an object: action 0 holds the start art (bits 12-19), option
 * (20-27) and art speed (28-35); action 1 the start position (signed
 * 10-bit x at bit 17, y at bit 27). */
#define START_ACTION 0x30
#define START_POSITION_ACTION 0x3C

/* Callback of the panel that was touched to open the next view. Clears
 * the panel's callbacks, hides it and listPanelA and stops sound29E0,
 * then opens the view that follows the current state:
 *   EDITOR_TOP: for an object without rule 0 it starts a new object (rule
 *     0 with default start settings, opened from action 0) and asks the
 *     first prompt (message 0x140000) with callbacks 80-82; otherwise it
 *     loads rule 0, shows the rule list with the cursor on the selected
 *     rule (and the object's name in the text buffer when adding is not
 *     locked) and goes to EDITOR_OBJECT_RULE;
 *   EDITOR_OBJECT_RULE: rule 0 opens the start settings (state 3, frame
 *     picker); an unused rule starts a new rule at the condition grid
 *     (EDITOR_PICK_CONDITION); a used rule opens its items
 *     (EDITOR_RULE_ITEM);
 *   EDITOR_RULE_ITEM: opens the kind grid of the selected condition or
 *     action (EDITOR_PICK_CONDITION / EDITOR_PICK_ACTION);
 *   EDITOR_WIN_GROUP: an empty group opens the win-condition grid, a used
 *     one its conditions (EDITOR_WIN_CONDITION);
 *   EDITOR_WIN_CONDITION: opens the win-condition grid.
 * In a lesson, items marked disabled (lock state 1) are opened (2) and
 * actionChanged is set. The start settings are reloaded from rule 0 each
 * time. Sounds 0x169-0x16D play on sound29E8 when the scene is enabled. */
extern "C" void OpenEditorModePanel(u8 *editor, u8 *panel) {

  s32 state;

  u8 *startRule;
  s32 isNew;
  s32 nextState;
  s32 sound;
  s8 newItem;
  u8 editingCondition;

  *(MemberCallbackRecord *)(panel + OFFSET_OF(EditorPanel, onUpdate)) = gNoCallback;
  *(MemberCallbackRecord *)(panel + OFFSET_OF(EditorPanel, onFinish)) = gNoCallback;
  SetControlVisibility(panel, 0);
  u8 **const game = &gSaveWriteRecord;
  startRule = (ED->object * GAME_RULES_PER_OBJECT) + ((*game) + GAME_RULES);
  SetControlVisibility(AT(listPanelA), 0);
  StopSoundHandle_02005be0(AT(sound29E0), 0);
  state = ED->state;
  switch (state) {
  case EDITOR_TOP:
    if (IsObjectRuleSlotUsed((*game), ED->object, 0) == 0) {
      ED->newRule = 1;
      ED->newItem = 0;
      ED->actionChanged = 0;
      ED->editingCondition = 0U;
      ED->item = EDITOR_FIRST_ACTION_ITEM;
      ED->rule = 0;
      ED->conditionIndex = 0;
      ED->actionIndex = 0;
      LoadEditingRule(editor);
      WriteRuleBits(CONDITION_BITS(ED->conditionIndex), 0, 4, 0);
      WriteRuleBits(ACTION_BITS(ED->actionIndex), 0, 4, 4);
      WriteRuleBits(ACTION_BITS(ED->actionIndex), 4, 8, 0);
      WriteRuleBits(ACTION_BITS(ED->actionIndex), 0xC, 8, 4);
      WriteRuleBits(ACTION_BITS(ED->actionIndex), 0x14, 8, 2);
      WriteRuleBits(ACTION_BITS(ED->actionIndex), 0x1C, 8, 2);
      if (gEditLock == EDIT_SESSION_LESSON) {
        if (ClampUnsigned_021e389c(ReadRuleBits(AT(editingRule.actions[0]), ACTION_LOCK_BIT, 2), 0,
                                   2) == LOCK_DISABLED) {
          WriteRuleBits(AT(editingRule.actions[0]), ACTION_LOCK_BIT, 2, LOCK_OPEN);
        }
        if (ClampUnsigned_021e389c(ReadRuleBits(AT(editingRule.actions[1]), ACTION_LOCK_BIT, 2), 0,
                                   2) == LOCK_DISABLED) {
          WriteRuleBits(AT(editingRule.actions[1]), ACTION_LOCK_BIT, 2, LOCK_OPEN);
        }
      }
      ED->previewArt = -1U;
      ED->option = 2U;
      ED->artSpeed = 2U;
      ED->startX = 0x60;
      ED->startY = 0x40;
      *AT(control.flags) =
          (u8)(*AT(control.flags) & ~CONTROL_BUSY);
      SizePromptToText(editor, AT(tilemaps[11]),
                       GetMessageString(&gMessageBank, 0x140000), 0x280, 0,
                       0xB, 0xC, 0x14);
      {
        MemberCallbackRecord c82;
        MemberCallbackRecord c81;
        MemberCallbackRecord c80;
        c80 = gMicrogameEditorCallbacks[80];
        c80.encodedThisAdjustment -= 112;
        c81 = gMicrogameEditorCallbacks[81];
        c81.encodedThisAdjustment -= 112;
        c82 = gMicrogameEditorCallbacks[82];
        c82.encodedThisAdjustment -= 112;
        ShowPromptChoice2(editor, 0, c82, c81, gNoCallback, c80,
                                        gNoCallback);
      }
      JumpObjectMotionForward(AT(controls2AC8[8]));
      return;
    }
    ED->rule = 0;
    ED->conditionIndex = 0;
    ED->actionIndex = 0;
    LoadEditingRule(editor);
    ED->previewArt =
        ClampUnsigned_021e389c(ReadRuleBits(startRule + START_ACTION, 0xC, 8), 0, 3);
    ED->option =
        ClampUnsigned_021e389c(ReadRuleBits(startRule + START_ACTION, 0x14, 8), 0, 2);
    ED->artSpeed =
        ClampUnsigned_021e389c(ReadRuleBits(startRule + START_ACTION, 0x1C, 8), 0, 4);
    ED->startX = ReadSignedRuleBits(startRule + START_POSITION_ACTION, 0x11, 0xA);
    ED->startY = ReadSignedRuleBits(startRule + START_POSITION_ACTION, 0x1B, 0xA);
    SetEditorInputMode2(editor);
    SetControlVisibility(AT(ruleButtons[6]), 1);
    PlaceDisplayObjectAt(
        AT(ruleButtons[6]),
        (u8 *)((ED->rule * sizeof(EditorControl)) + (s32)AT(ruleButtons)));
    ShowSlidingEditorControl_02203498(editor, AT(rulePanel), 0, 0);
    if (IsNewRuleLocked(editor) == 0) {
      SetMessageArg(AT(textBuffer), 2, GetObjectName((*game), ED->object));
      ExpandTextMarkers(AT(textBuffer), GetMessageString(&gMessageBank, 0x150004));
    }
    ED->nextState = EDITOR_OBJECT_RULE;
    AdvanceSequenceCounter(AT(state), 0);
    DrawObjectRuleList(editor);
    LoadEditorModePanelTilemapA(editor);
    RefreshObjectSlotEditButtons(editor);
    if (IsSaveFlag2ClearOrEditLocked() != 0) {
      PlaySoundIfEnabled(AT(sound29E8), 0x16A);
      return;
    }
    return;
  case EDITOR_OBJECT_RULE:
    ED->conditionIndex = 0;
    ED->actionIndex = 0;
    ED->editingCondition = 1U;
    ED->previewArt =
        ClampUnsigned_021e389c(ReadRuleBits(startRule + START_ACTION, 0xC, 8), 0, 3);
    ED->option =
        ClampUnsigned_021e389c(ReadRuleBits(startRule + START_ACTION, 0x14, 8), 0, 2);
    ED->artSpeed =
        ClampUnsigned_021e389c(ReadRuleBits(startRule + START_ACTION, 0x1C, 8), 0, 4);
    ED->startX = ReadSignedRuleBits(startRule + START_POSITION_ACTION, 0x11, 0xA);
    ED->startY = ReadSignedRuleBits(startRule + START_POSITION_ACTION, 0x1B, 0xA);
    if (ED->rule == 0) {
      ED->newRule = 0;
      ED->newItem = 0;
      ED->actionChanged = 0;
      ED->item = EDITOR_FIRST_ACTION_ITEM;
      if (gEditLock == EDIT_SESSION_LESSON) {
        if (ClampUnsigned_021e389c(ReadRuleBits(AT(editingRule.actions[0]), ACTION_LOCK_BIT, 2), 0,
                                   2) == LOCK_DISABLED) {
          ED->actionChanged = 1;
          WriteRuleBits(AT(editingRule.actions[0]), ACTION_LOCK_BIT, 2, LOCK_OPEN);
        }
        if (ClampUnsigned_021e389c(ReadRuleBits(AT(editingRule.actions[1]), ACTION_LOCK_BIT, 2), 0,
                                   2) == LOCK_DISABLED) {
          ED->actionChanged = 1;
          WriteRuleBits(AT(editingRule.actions[1]), ACTION_LOCK_BIT, 2, LOCK_OPEN);
        }
      }
      LoadEditorRowTilesNext(editor);
      LoadEditorPanelTiles3480(editor);
      ED->nextState = 3;
      AdvanceSequenceCounter(AT(state), 0);
      OpenEditorArtChoice(editor, 0);
      if (IsSaveFlag2ClearOrEditLocked() != 0) {
        PlaySoundIfEnabled(AT(sound29E8), 0x169);
      }
    } else if (IsObjectRuleSlotUsed((*game), ED->object, ED->rule) == 0) {
      ED->newRule = 1;
      ED->newItem = 0;
      ED->actionChanged = 0;
      ED->conditionIndex = 0;
      LoadEditorRowTilesNext(editor);
      LoadEditorPanelTiles1180(editor);
      ED->nextState = EDITOR_PICK_CONDITION;
      AdvanceSequenceCounter(AT(state), 0);
      LoadEditorChoiceGrid(editor, 0);
      if (IsSaveFlag2ClearOrEditLocked() != 0) {
        PlaySoundIfEnabled(AT(sound29E8), 0x16C);
      }
    } else {
      ED->newRule = 0;
      ED->newItem = 0;
      ED->actionChanged = 0;
      ED->nextState = EDITOR_RULE_ITEM;
      AdvanceSequenceCounter(AT(state), 0);
      OpenEditorListPanel(editor, 0);
    }
    ShowEditorModeButtons(editor);
    return;
  case EDITOR_RULE_ITEM:
    ED->newRule = 0;
    ED->newItem = 0;
    if ((s32)ED->item < EDITOR_FIRST_ACTION_ITEM) {
      isNew = IsFirstEmptyConditionItem(editor, ED->item);
    } else {
      isNew = IsFirstEmptyActionItem(editor, ED->item);
    }
    if (isNew != 0) {
      ED->newItem = 1;
    }
    editingCondition = 0;
    ED->actionChanged = 0;
    if ((s32)ED->item < EDITOR_FIRST_ACTION_ITEM) {
      editingCondition = 1;
    }
    ED->editingCondition = editingCondition;
    ED->conditionIndex = (s32)ED->item;
    ED->actionIndex = (s32)(ED->item - EDITOR_FIRST_ACTION_ITEM);
    LoadEditingRule(editor);
    if (gEditLock == EDIT_SESSION_LESSON) {
      if (ED->editingCondition != 0) {
        if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION_BITS(ED->conditionIndex),
                                                CONDITION_LOCK_BIT, 2),
                                   0, 2) == LOCK_DISABLED) {
          ED->actionChanged = 1;
          WriteRuleBits(CONDITION_BITS(ED->conditionIndex), CONDITION_LOCK_BIT, 2, LOCK_OPEN);
        }
      } else if (ClampUnsigned_021e389c(
                     ReadRuleBits((ED->actionIndex * 0xC) + AT(editingRule.actions),
                                  ACTION_LOCK_BIT, 2),
                     0, 2) == LOCK_DISABLED) {
        ED->actionChanged = 1;
        WriteRuleBits(ACTION_BITS(ED->actionIndex), ACTION_LOCK_BIT, 2, LOCK_OPEN);
      }
    }
    ED->previewArt =
        ClampUnsigned_021e389c(ReadRuleBits(startRule + START_ACTION, 0xC, 8), 0, 3);
    ED->option =
        ClampUnsigned_021e389c(ReadRuleBits(startRule + START_ACTION, 0x14, 8), 0, 2);
    ED->artSpeed =
        ClampUnsigned_021e389c(ReadRuleBits(startRule + START_ACTION, 0x1C, 8), 0, 4);
    ED->startX = ReadSignedRuleBits(startRule + START_POSITION_ACTION, 0x11, 0xA);
    ED->startY = ReadSignedRuleBits(startRule + START_POSITION_ACTION, 0x1B, 0xA);
    if ((s32)ED->item < EDITOR_FIRST_ACTION_ITEM) {
      LoadEditorPanelTiles1180(editor);
    } else {
      LoadEditorPanelTiles1400(editor);
    }
    if ((s32)ED->item < EDITOR_FIRST_ACTION_ITEM) {
      nextState = EDITOR_PICK_CONDITION;
    } else {
      nextState = EDITOR_PICK_ACTION;
    }
    ED->nextState = nextState;
    AdvanceSequenceCounter(AT(state), 0);
    LoadEditorChoiceGrid(editor, 0);
    if ((s32)ED->item < EDITOR_FIRST_ACTION_ITEM) {
      sound = 0x16C;
    } else {
      sound = 0x16D;
    }
    if (IsSaveFlag2ClearOrEditLocked() != 0) {
      PlaySoundIfEnabled(AT(sound29E8), sound);
      return;
    }
    break;
  case EDITOR_WIN_GROUP:
    if (IsWinConditionGroupUsed((*game), ED->rule) == 0) {
      ED->newRule = 1;
      ED->newItem = 0;
      ED->actionChanged = 0;
      ED->conditionIndex = 0;
      LoadEditingRule(editor);
      LoadEditorRowTilesOffset30(editor);
      ED->nextState = EDITOR_PICK_WIN_CONDITION;
      AdvanceSequenceCounter(AT(state), 0);
      OpenEditorObjectChoice(editor, 0);
      return;
    }
    ED->nextState = EDITOR_WIN_CONDITION;
    AdvanceSequenceCounter(AT(state), 0);
    OpenEditorListPanel(editor, 0);
    return;
  case EDITOR_WIN_CONDITION:
    ED->newRule = 0;
    if (ED->item == CountWinConditions((ED->rule * 6) + ((*game) + GAME_WIN_CONDITIONS))) {
      newItem = 1;
    } else {
      newItem = 0;
    }
    ED->newItem = newItem;
    ED->actionChanged = 0;
    ED->conditionIndex = (s32)ED->item;
    LoadEditingRule(editor);
    ED->nextState = EDITOR_PICK_WIN_CONDITION;
    AdvanceSequenceCounter(AT(state), 0);
    OpenEditorObjectChoice(editor, 0);
    break;
  }
}
