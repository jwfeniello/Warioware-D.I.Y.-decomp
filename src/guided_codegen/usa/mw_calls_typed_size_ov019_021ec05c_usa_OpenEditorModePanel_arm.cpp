/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenEditorModePanel ov019_021ec05c_usa_OpenEditorModePanel
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
#define WriteRuleBits target_0202d610
#define AdvanceSequenceCounter target_02001c50
#define ReadSignedRuleBits target_0202d6f8
#define CopyEditorRecordToSlot target_021fd4e8
#define ApplySpriteIfEnabled target_02005b84
#define IsSceneEnabled target_02039dbc
#define SetControlVisibility target_0200ea20
#define GetMessageString target_0200c3cc
#define IsObjectRuleSlotUsed target_02030a34
#define LoadEditorRowTilesNext target_021f7370
#define LoadEditorPanelTiles1180 target_021f73c0
#define OpenEditorListPanel target_021fde10
#define LoadEditorChoiceGrid target_021fe0d0
#define OpenEditorChoiceGridPanel target_021ffe5c
#define StopSoundHandle_02005be0 target_02005be0
#define ExpandTextMarkers target_0200c084
#define SetMessageArg target_0200c250
#define CloseControlIfOpen target_0200e4a4
#define MoveControlToControl target_0200ef78
#define CountPackedEntries target_0202de9c
#define IsEditorRuleSet target_02030ad8
#define ClearObjectNameEntry target_02030f94
#define ConfigurePromptActions_02038290 target_02038290
#define SizePromptToText target_020388fc
#define DrawMenuRowMessages_021f6a54 target_021f6a54
#define LoadEditorPanelTiles1400 target_021f7418
#define LoadEditorPanelTiles3480 target_021f7684
#define LoadEditorRowTilesOffset30 target_021f77a8
#define LoadEditorModePanelTilemapA target_021f7d38
#define RefreshObjectSlotEditButtons target_021fab54
#define LoadEditorFramePicker target_0220044c
#define ShowSlidingEditorControl_02203498 target_02203498
#define ShowEditorModeButtons target_02203680
#define SetEditorInputMode2 target_02204418
#define IsCurrentEditorCellType target_02206328
#define IsNextRuleSlotIndex target_02206380
#define IsEditorFeatureUnlocked target_022063dc
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned u32;
#define M2C_FIELD(ptr, t, k) (*(t)((u8 *)(ptr) + (k)))
extern "C" {
extern MemberCallbackRecord target_020bfc00, target_0220b5e0[];
int AdvanceSequenceCounter(u8 *, int);
int ApplySpriteIfEnabled(u8 *, int);
int StopSoundHandle_02005be0(u8 *, int);
int ExpandTextMarkers(u8 *, int);
int SetMessageArg(u8 *, int, int);
int GetMessageString(void *, int);
int CloseControlIfOpen(u8 *);
int SetControlVisibility(u8 *, int);
int MoveControlToControl(u8 *, u8 *);
int WriteRuleBits(u8 *, int, int, int);
int ReadRuleBits(u8 *, int, int);
int ReadSignedRuleBits(u8 *, int, int);
int CountPackedEntries(u8 *);
int IsObjectRuleSlotUsed(u8 *, int, int);
int IsEditorRuleSet(u8 *, int);
int ClearObjectNameEntry(u8 *, int);
void ConfigurePromptActions_02038290(u8 *, int, MemberCallbackRecord, MemberCallbackRecord,
                     MemberCallbackRecord, MemberCallbackRecord,
                     MemberCallbackRecord);
int SizePromptToText(u8 *, u8 *, int, int, int, int, int, int);
int IsSceneEnabled();
extern int target_021a2760;
extern int target_021a2c24;
extern u8 *target_021cb850;
int ClampUnsigned_021e389c(int, int, int);
int DrawMenuRowMessages_021f6a54(u8 *);
int LoadEditorRowTilesNext(u8 *);
int LoadEditorPanelTiles1180(u8 *);
int LoadEditorPanelTiles1400(u8 *);
int LoadEditorPanelTiles3480(u8 *);
int LoadEditorRowTilesOffset30(u8 *);
int LoadEditorModePanelTilemapA(u8 *);
int RefreshObjectSlotEditButtons(u8 *);
int CopyEditorRecordToSlot(u8 *);
int OpenEditorListPanel(u8 *, int);
int LoadEditorChoiceGrid(u8 *, int);
int OpenEditorChoiceGridPanel(u8 *, int);
int LoadEditorFramePicker(u8 *, int);
int ShowSlidingEditorControl_02203498(u8 *, u8 *, int, int);
int ShowEditorModeButtons(u8 *);
int SetEditorInputMode2(u8 *);
int IsCurrentEditorCellType(u8 *, int);
int IsNextRuleSlotIndex(u8 *, int);
int IsEditorFeatureUnlocked(u8 *);
}
struct EditorModeState {
  u8 gap177968[1840];
  s32 mode;
  s32 nextMode;
  u8 gap178024[48];
  s32 objectIndex;
  s32 slotIndex;
  u8 gap178152[120];
  s32 recordIndex;
  s32 actionRecordIndex;
  s8 selectionFlag;
  s8 optionFlag;
  s8 changedFlag;
  u8 enabledFlag;
  u32 f178164;
  u32 option;
  u32 choice;
  s16 f178176;
  s16 f178178;
  u8 gap178184[4];
  s32 actionIndex;
};
struct ActionPreviewRecord {
  u8 data[12];
};

extern "C" void OpenEditorModePanel(u8 *editor, u8 *panel) {

  s32 mode;

  u8 *objectRecord;
  s32 selected;
  s32 nextMode;
  s32 sound;
  s8 optionFlag;
  u8 enabled;

  *(MemberCallbackRecord *)(panel + 0x5C) = target_020bfc00;
  *(MemberCallbackRecord *)(panel + 0xB4) = target_020bfc00;
  SetControlVisibility(panel, 0);
  u8 **const model = &target_021cb850;
  objectRecord =
      (((EditorModeState *)(editor + 0x2b000))->objectIndex * 0x2D0) +
      ((*model) + 0xBB89);
  SetControlVisibility(editor + 0x11C80, 0);
  StopSoundHandle_02005be0(editor + 0x29E0, 0);
  mode = ((EditorModeState *)(editor + 0x2b000))->mode;
  switch (mode) {
  case 0x0:
    if (IsObjectRuleSlotUsed((*model),
                        ((EditorModeState *)(editor + 0x2b000))->objectIndex,
                        0) == 0) {
      ((EditorModeState *)(editor + 0x2b000))->selectionFlag = 1;
      ((EditorModeState *)(editor + 0x2b000))->optionFlag = 0;
      ((EditorModeState *)(editor + 0x2b000))->changedFlag = 0;
      ((EditorModeState *)(editor + 0x2b000))->enabledFlag = 0U;
      ((EditorModeState *)(editor + 0x2b000))->actionIndex = 6;
      ((EditorModeState *)(editor + 0x2b000))->slotIndex = 0;
      ((EditorModeState *)(editor + 0x2b000))->recordIndex = 0;
      ((EditorModeState *)(editor + 0x2b000))->actionRecordIndex = 0;
      CopyEditorRecordToSlot(editor);
      WriteRuleBits(
          editor + 0x2B770 +
              (((EditorModeState *)(editor + 0x2b000))->recordIndex * 8),
          0, 4, 0);
      WriteRuleBits(
          editor + 0x2b7a0 +
              ((EditorModeState *)(editor + 0x2b000))->actionRecordIndex * 12,
          0, 4, 4);
      WriteRuleBits(
          editor + 0x2b7a0 +
              ((EditorModeState *)(editor + 0x2b000))->actionRecordIndex * 12,
          4, 8, 0);
      WriteRuleBits(
          editor + 0x2b7a0 +
              ((EditorModeState *)(editor + 0x2b000))->actionRecordIndex * 12,
          0xC, 8, 4);
      WriteRuleBits(
          editor + 0x2b7a0 +
              ((EditorModeState *)(editor + 0x2b000))->actionRecordIndex * 12,
          0x14, 8, 2);
      WriteRuleBits(
          editor + 0x2b7a0 +
              ((EditorModeState *)(editor + 0x2b000))->actionRecordIndex * 12,
          0x1C, 8, 2);
      if (target_021a2c24 == 4) {
        if (ClampUnsigned_021e389c(ReadRuleBits((editor + 0x2B7A0), 0x44, 2), 0,
                            2) == 1) {
          WriteRuleBits(editor + 0x2B7A0, 0x44, 2, 2);
        }
        if (ClampUnsigned_021e389c(ReadRuleBits((editor + 0x2B7AC), 0x44, 2), 0,
                            2) == 1) {
          WriteRuleBits(editor + 0x2B7AC, 0x44, 2, 2);
        }
      }
      ((EditorModeState *)(editor + 0x2b000))->f178164 = -1U;
      ((EditorModeState *)(editor + 0x2b000))->option = 2U;
      ((EditorModeState *)(editor + 0x2b000))->choice = 2U;
      ((EditorModeState *)(editor + 0x2b000))->f178176 = 0x60;
      ((EditorModeState *)(editor + 0x2b000))->f178178 = 0x40;
      M2C_FIELD(editor, u8 *, 0x58) =
          (u8)(M2C_FIELD(editor, u8 *, 0x58) & ~0x80);
      SizePromptToText(editor, editor + 0x29C4,
                      GetMessageString(&target_021a2760, 0x140000), 0x280, 0,
                      0xB, 0xC, 0x14);
      {
        MemberCallbackRecord c82;
        MemberCallbackRecord c81;
        MemberCallbackRecord c80;
        c80 = target_0220b5e0[80];
        c80.encodedThisAdjustment -= 112;
        c81 = target_0220b5e0[81];
        c81.encodedThisAdjustment -= 112;
        c82 = target_0220b5e0[82];
        c82.encodedThisAdjustment -= 112;
        ConfigurePromptActions_02038290(editor, 0, c82, c81, target_020bfc00, c80,
                        target_020bfc00);
      }
      CloseControlIfOpen(editor + 0x3648);
      return;
    }
    ((EditorModeState *)(editor + 0x2b000))->slotIndex = 0;
    ((EditorModeState *)(editor + 0x2b000))->recordIndex = 0;
    ((EditorModeState *)(editor + 0x2b000))->actionRecordIndex = 0;
    CopyEditorRecordToSlot(editor);
    ((EditorModeState *)(editor + 0x2b000))->f178164 =
        ClampUnsigned_021e389c(ReadRuleBits(objectRecord + 0x30, 0xC, 8), 0, 3);
    ((EditorModeState *)(editor + 0x2b000))->option =
        ClampUnsigned_021e389c(ReadRuleBits(objectRecord + 0x30, 0x14, 8), 0, 2);
    ((EditorModeState *)(editor + 0x2b000))->choice =
        ClampUnsigned_021e389c(ReadRuleBits(objectRecord + 0x30, 0x1C, 8), 0, 4);
    ((EditorModeState *)(editor + 0x2b000))->f178176 =
        ReadSignedRuleBits(objectRecord + 0x3C, 0x11, 0xA);
    ((EditorModeState *)(editor + 0x2b000))->f178178 =
        ReadSignedRuleBits(objectRecord + 0x3C, 0x1B, 0xA);
    SetEditorInputMode2(editor);
    SetControlVisibility(editor + 0x15158, 1);
    MoveControlToControl(
        editor + 0x15158,
        (u8 *)((((EditorModeState *)(editor + 0x2b000))->slotIndex * 0x170) +
               (s32)(editor + 0x148B8)));
    ShowSlidingEditorControl_02203498(editor, editor + 0x147E0, 0, 0);
    if (IsEditorFeatureUnlocked(editor) == 0) {
      SetMessageArg(
          editor + 0x5FE90, 2,
          ClearObjectNameEntry(
              (*model), ((EditorModeState *)(editor + 0x2b000))->objectIndex));
      ExpandTextMarkers(editor + 0x5FE90,
                      GetMessageString(&target_021a2760, 0x150004));
    }
    ((EditorModeState *)(editor + 0x2b000))->nextMode = 1;
    AdvanceSequenceCounter(editor + 0x2B730, 0);
    DrawMenuRowMessages_021f6a54(editor);
    LoadEditorModePanelTilemapA(editor);
    RefreshObjectSlotEditButtons(editor);
    if (IsSceneEnabled() != 0) {
      ApplySpriteIfEnabled(editor + 0x29E8, 0x16A);
      return;
    }
    return;
  case 0x1:
    ((EditorModeState *)(editor + 0x2b000))->recordIndex = 0;
    ((EditorModeState *)(editor + 0x2b000))->actionRecordIndex = 0;
    ((EditorModeState *)(editor + 0x2b000))->enabledFlag = 1U;
    ((EditorModeState *)(editor + 0x2b000))->f178164 =
        ClampUnsigned_021e389c(ReadRuleBits(objectRecord + 0x30, 0xC, 8), 0, 3);
    ((EditorModeState *)(editor + 0x2b000))->option =
        ClampUnsigned_021e389c(ReadRuleBits(objectRecord + 0x30, 0x14, 8), 0, 2);
    ((EditorModeState *)(editor + 0x2b000))->choice =
        ClampUnsigned_021e389c(ReadRuleBits(objectRecord + 0x30, 0x1C, 8), 0, 4);
    ((EditorModeState *)(editor + 0x2b000))->f178176 =
        ReadSignedRuleBits(objectRecord + 0x3C, 0x11, 0xA);
    ((EditorModeState *)(editor + 0x2b000))->f178178 =
        ReadSignedRuleBits(objectRecord + 0x3C, 0x1B, 0xA);
    if (((EditorModeState *)(editor + 0x2b000))->slotIndex == 0) {
      ((EditorModeState *)(editor + 0x2b000))->selectionFlag = 0;
      ((EditorModeState *)(editor + 0x2b000))->optionFlag = 0;
      ((EditorModeState *)(editor + 0x2b000))->changedFlag = 0;
      ((EditorModeState *)(editor + 0x2b000))->actionIndex = 6;
      if (target_021a2c24 == 4) {
        if (ClampUnsigned_021e389c(ReadRuleBits((editor + 0x2B7A0), 0x44, 2), 0,
                            2) == 1) {
          ((EditorModeState *)(editor + 0x2b000))->changedFlag = 1;
          WriteRuleBits(editor + 0x2B7A0, 0x44, 2, 2);
        }
        if (ClampUnsigned_021e389c(ReadRuleBits((editor + 0x2B7AC), 0x44, 2), 0,
                            2) == 1) {
          ((EditorModeState *)(editor + 0x2b000))->changedFlag = 1;
          WriteRuleBits(editor + 0x2B7AC, 0x44, 2, 2);
        }
      }
      LoadEditorRowTilesNext(editor);
      LoadEditorPanelTiles3480(editor);
      ((EditorModeState *)(editor + 0x2b000))->nextMode = 3;
      AdvanceSequenceCounter(editor + 0x2B730, 0);
      LoadEditorFramePicker(editor, 0);
      if (IsSceneEnabled() != 0) {
        ApplySpriteIfEnabled(editor + 0x29E8, 0x169);
      }
    } else if (IsObjectRuleSlotUsed(
                   (*model),
                   ((EditorModeState *)(editor + 0x2b000))->objectIndex,
                   ((EditorModeState *)(editor + 0x2b000))->slotIndex) == 0) {
      ((EditorModeState *)(editor + 0x2b000))->selectionFlag = 1;
      ((EditorModeState *)(editor + 0x2b000))->optionFlag = 0;
      ((EditorModeState *)(editor + 0x2b000))->changedFlag = 0;
      ((EditorModeState *)(editor + 0x2b000))->recordIndex = 0;
      LoadEditorRowTilesNext(editor);
      LoadEditorPanelTiles1180(editor);
      ((EditorModeState *)(editor + 0x2b000))->nextMode = 0xE;
      AdvanceSequenceCounter(editor + 0x2B730, 0);
      LoadEditorChoiceGrid(editor, 0);
      if (IsSceneEnabled() != 0) {
        ApplySpriteIfEnabled(editor + 0x29E8, 0x16C);
      }
    } else {
      ((EditorModeState *)(editor + 0x2b000))->selectionFlag = 0;
      ((EditorModeState *)(editor + 0x2b000))->optionFlag = 0;
      ((EditorModeState *)(editor + 0x2b000))->changedFlag = 0;
      ((EditorModeState *)(editor + 0x2b000))->nextMode = 0xD;
      AdvanceSequenceCounter(editor + 0x2B730, 0);
      OpenEditorListPanel(editor, 0);
    }
    ShowEditorModeButtons(editor);
    return;
  case 0xD:
    ((EditorModeState *)(editor + 0x2b000))->selectionFlag = 0;
    ((EditorModeState *)(editor + 0x2b000))->optionFlag = 0;
    if ((s32)((EditorModeState *)(editor + 0x2b000))->actionIndex < 6) {
      selected = IsCurrentEditorCellType(
          editor, ((EditorModeState *)(editor + 0x2b000))->actionIndex);
    } else {
      selected = IsNextRuleSlotIndex(
          editor, ((EditorModeState *)(editor + 0x2b000))->actionIndex);
    }
    if (selected != 0) {
      ((EditorModeState *)(editor + 0x2b000))->optionFlag = 1;
    }
    enabled = 0;
    ((EditorModeState *)(editor + 0x2b000))->changedFlag = 0;
    if ((s32)((EditorModeState *)(editor + 0x2b000))->actionIndex < 6) {
      enabled = 1;
    }
    ((EditorModeState *)(editor + 0x2b000))->enabledFlag = enabled;
    ((EditorModeState *)(editor + 0x2b000))->recordIndex =
        (s32)((EditorModeState *)(editor + 0x2b000))->actionIndex;
    ((EditorModeState *)(editor + 0x2b000))->actionRecordIndex =
        (s32)(((EditorModeState *)(editor + 0x2b000))->actionIndex - 6);
    CopyEditorRecordToSlot(editor);
    if (target_021a2c24 == 4) {
      if (((EditorModeState *)(editor + 0x2b000))->enabledFlag != 0) {
        if (ClampUnsigned_021e389c(
                ReadRuleBits(
                    (editor + 0x2B770 +
                     (((EditorModeState *)(editor + 0x2b000))->recordIndex *
                      8)),
                    0x34, 2),
                0, 2) == 1) {
          ((EditorModeState *)(editor + 0x2b000))->changedFlag = 1;
          WriteRuleBits(
              editor + 0x2B770 +
                  (((EditorModeState *)(editor + 0x2b000))->recordIndex * 8),
              0x34, 2, 2);
        }
      } else if (ClampUnsigned_021e389c(
                     ReadRuleBits((((EditorModeState *)(editor + 0x2b000))
                                          ->actionRecordIndex *
                                      0xC) +
                                         (editor + 0x2B7A0),
                                     0x44, 2),
                     0, 2) == 1) {
        ((EditorModeState *)(editor + 0x2b000))->changedFlag = 1;
        WriteRuleBits(
            editor + 0x2b7a0 +
                ((EditorModeState *)(editor + 0x2b000))->actionRecordIndex * 12,
            0x44, 2, 2);
      }
    }
    ((EditorModeState *)(editor + 0x2b000))->f178164 =
        ClampUnsigned_021e389c(ReadRuleBits(objectRecord + 0x30, 0xC, 8), 0, 3);
    ((EditorModeState *)(editor + 0x2b000))->option =
        ClampUnsigned_021e389c(ReadRuleBits(objectRecord + 0x30, 0x14, 8), 0, 2);
    ((EditorModeState *)(editor + 0x2b000))->choice =
        ClampUnsigned_021e389c(ReadRuleBits(objectRecord + 0x30, 0x1C, 8), 0, 4);
    ((EditorModeState *)(editor + 0x2b000))->f178176 =
        ReadSignedRuleBits(objectRecord + 0x3C, 0x11, 0xA);
    ((EditorModeState *)(editor + 0x2b000))->f178178 =
        ReadSignedRuleBits(objectRecord + 0x3C, 0x1B, 0xA);
    if ((s32)((EditorModeState *)(editor + 0x2b000))->actionIndex < 6) {
      LoadEditorPanelTiles1180(editor);
    } else {
      LoadEditorPanelTiles1400(editor);
    }
    if ((s32)((EditorModeState *)(editor + 0x2b000))->actionIndex < 6) {
      nextMode = 0xE;
    } else {
      nextMode = 0x1E;
    }
    ((EditorModeState *)(editor + 0x2b000))->nextMode = nextMode;
    AdvanceSequenceCounter(editor + 0x2B730, 0);
    LoadEditorChoiceGrid(editor, 0);
    if ((s32)((EditorModeState *)(editor + 0x2b000))->actionIndex < 6) {
      sound = 0x16C;
    } else {
      sound = 0x16D;
    }
    if (IsSceneEnabled() != 0) {
      ApplySpriteIfEnabled(editor + 0x29E8, sound);
      return;
    }
    break;
  case 0x40:
    if (IsEditorRuleSet((*model),
                        ((EditorModeState *)(editor + 0x2b000))->slotIndex) ==
        0) {
      ((EditorModeState *)(editor + 0x2b000))->selectionFlag = 1;
      ((EditorModeState *)(editor + 0x2b000))->optionFlag = 0;
      ((EditorModeState *)(editor + 0x2b000))->changedFlag = 0;
      ((EditorModeState *)(editor + 0x2b000))->recordIndex = 0;
      CopyEditorRecordToSlot(editor);
      LoadEditorRowTilesOffset30(editor);
      ((EditorModeState *)(editor + 0x2b000))->nextMode = 0x42;
      AdvanceSequenceCounter(editor + 0x2B730, 0);
      OpenEditorChoiceGridPanel(editor, 0);
      return;
    }
    ((EditorModeState *)(editor + 0x2b000))->nextMode = 0x41;
    AdvanceSequenceCounter(editor + 0x2B730, 0);
    OpenEditorListPanel(editor, 0);
    return;
  case 0x41:
    ((EditorModeState *)(editor + 0x2b000))->selectionFlag = 0;
    if (((EditorModeState *)(editor + 0x2b000))->actionIndex ==
        CountPackedEntries(
            (((EditorModeState *)(editor + 0x2b000))->slotIndex * 6) +
            ((*model) + 0xE5B9))) {
      optionFlag = 1;
    } else {
      optionFlag = 0;
    }
    ((EditorModeState *)(editor + 0x2b000))->optionFlag = optionFlag;
    ((EditorModeState *)(editor + 0x2b000))->changedFlag = 0;
    ((EditorModeState *)(editor + 0x2b000))->recordIndex =
        (s32)((EditorModeState *)(editor + 0x2b000))->actionIndex;
    CopyEditorRecordToSlot(editor);
    ((EditorModeState *)(editor + 0x2b000))->nextMode = 0x42;
    AdvanceSequenceCounter(editor + 0x2B730, 0);
    OpenEditorChoiceGridPanel(editor, 0);
    break;
  }
}
