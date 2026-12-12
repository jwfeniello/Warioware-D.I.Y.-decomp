/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CommitEditorActionChanges ov019_021e630c_usa_CommitEditorActionChanges
#define WriteRuleBits target_0202d610
#define CallWriteRuleBits target_0202d684
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
#define PositionEditorPanel_0220421c target_0220421c
#define SetAnimationActive target_0200ee2c
#define CopyCurrentEditorCellData target_021fd558
#define InvalidateEditorListItems target_021fc764
#define ClearEditorControlsDirtyFlag target_022036c0
#define GetObjectAnimationByte16 target_02031458
#define ActivateButtonAndPlaySound target_02037bd4
#define ReleaseHandle_0208c230 target_0208c230
#define GetEditorModePanel target_022059e8
#define StopSoundHandle_02005be0 target_02005be0
#define SetAnimationCallback target_0200ee5c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define ResetEditorIdleTimer target_02039d3c
#define SuspendEditorPanelControls target_021e4714
#define AnimateEditorSlotControlMove target_021fd270
#define ClearEditorActionHighlights target_021fd344
#define SetupActionPanelSlide target_02202f80
#define SetupScrolledPanelSlideA target_02203014
#define GetEditorToolbarOffset target_02203634
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef int s32;
typedef unsigned u32;
#define M2C_FIELD(ptr, t, k) (*(t)((u8 *)(ptr) + (k)))
extern "C" {
extern MemberCallbackRecord target_020bfc00;
int StopSoundHandle_02005be0(u8 *, int);
int SetAnimationActive(u8 *, int);
int SetAnimationCallback(u8 *, int, MemberCallbackRecord);
int MoveWidgetToAbsolutePositionAlt(u8 *, int, int, int, int);
void WriteRuleBits(void *, int, int, int);
int CallWriteRuleBits(void *, int, int, int);
int ReadRuleBits(void *, int, int);
int GetObjectAnimationByte16(int, int, int);
int ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int);
int ResetEditorIdleTimer(u8 *);
int ReleaseHandle_0208c230(u8 *, int);
extern int target_021cad24;
int ClampUnsigned_021e389c(int, int, int);
int SuspendEditorPanelControls(u8 *, u8 *);
int InvalidateEditorListItems(u8 *);
int AnimateEditorSlotControlMove(u8 *, int, int);
int ClearEditorActionHighlights(u8 *);
int CopyCurrentEditorCellData(u8 *);
int SetupActionPanelSlide(u8 *, u8 *);
int SetupScrolledPanelSlideA(u8 *, u8 *);
int GetEditorToolbarOffset(u8 *);
int ClearEditorControlsDirtyFlag(u8 *);
int PositionEditorPanel_0220421c(u8 *, MemberCallbackRecord);
u8 *GetEditorModePanel(u8 *);
}
struct EditorActionState {
  u8 gap177968[1840];
  s32 mode;
  u8 gap178024[52];
  s32 objectIndex;
  u8 gap178152[124];
  s32 recordIndex;
  s32 actionRecordIndex;
  u8 selectionFlag;
  u8 gap178164[3];
  s32 f178164;
  s32 option;
  s32 choice;
  s16 savedLeft;
  s16 savedTop;
  s16 savedRight;
  s16 savedBottom;
  u8 gap178188[4];
  s32 selectedX;
  s32 selectedY;
  s32 selectedObject;
  s32 selectedItem;
  s32 f178204;
  s32 selectedChoice;
  u8 gap178222[10];
  s16 left;
  s16 top;
  s16 right;
  s16 bottom;
};

extern "C" void CommitEditorActionChanges(u8 *editor,
                                                             u8 *panel) {
  s32 temp_r0;
  s32 recordIndex;
  s32 temp_r0_4;
  s32 temp_r0_5;
  s32 temp_r0_6;
  s32 temp_r2;
  s32 actionOffset;
  s32 mode;
  u8 *optionData;
  u8 *nextControl;
  u8 *actionRecords;
  u8 *record;

  temp_r0 = ((EditorActionState *)(editor + 0x2b000))->mode;
  switch (temp_r0) {
  case 0x41:
  case 0xD:
    SuspendEditorPanelControls(editor, panel);
    break;
  case 0x1D:
    M2C_FIELD(editor, u8 *, 0x58) = (u8)(M2C_FIELD(editor, u8 *, 0x58) | 0x80);
    break;
  case 0x44:
  case 0x3F:
  case 0x1C:
  case 0xC:
    ActivateButtonAndPlaySound(editor, panel, 0, 1, 0);
    M2C_FIELD(editor, u8 *, 0x58) = (u8)(M2C_FIELD(editor, u8 *, 0x58) | 0x80);
    SetupScrolledPanelSlideA(editor, GetEditorModePanel(editor));
    break;
  default:
    ActivateButtonAndPlaySound(editor, panel, 0, 1, 0);
    M2C_FIELD(editor, u8 *, 0x58) = (u8)(M2C_FIELD(editor, u8 *, 0x58) | 0x80);
    nextControl = GetEditorModePanel(editor);
    if (nextControl != 0) {
      SetupActionPanelSlide(editor, nextControl);
    }
    break;
  }
  StopSoundHandle_02005be0(editor + 0x29E0, 0);
  SetAnimationActive(editor + 0xC84, 0);
  mode = ((EditorActionState *)(editor + 0x2b000))->mode;
  actionOffset =
      ((EditorActionState *)(editor + 0x2b000))->actionRecordIndex * 0xC;
  recordIndex = ((EditorActionState *)(editor + 0x2b000))->recordIndex;
  record = editor + 0x2B770 + (recordIndex * 8);
  actionRecords = editor + 0x2B7A0;
  optionData = editor + 0x2B848;
  switch (mode) {
  default:
    break;
  case 0x3:
    WriteRuleBits(actionRecords + actionOffset, 0xC, 8,
                    ((EditorActionState *)(editor + 0x2b000))->selectedItem);
    ((EditorActionState *)(editor + 0x2b000))->f178164 =
        (s32)((EditorActionState *)(editor + 0x2b000))->selectedItem;
    if (GetObjectAnimationByte16(
            M2C_FIELD(&target_021cad24, s32 *, 0xB2C),
            ((EditorActionState *)(editor + 0x2b000))->objectIndex,
            ((EditorActionState *)(editor + 0x2b000))->selectedItem) == 1) {
    case 0x4: {
      WriteRuleBits(
          (editor + 0x2b7a0 +
           (((EditorActionState *)(editor + 0x2b000))->actionRecordIndex) * 12),
          20, 8, ((EditorActionState *)(editor + 0x2b000))->option);
      EditorActionState *state = (EditorActionState *)(editor + 0x2b000);
      int current =
          ((EditorActionState *)(editor + 0x2b000))->actionRecordIndex;
      u8 *record = editor + 0x2b7a0 + current * 12;
      int value = ((EditorActionState *)(editor + 0x2b000))->choice;
      WriteRuleBits(record, 28, 8,
                      (state->actionRecordIndex = current + 1, value));
      WriteRuleBits(
          (editor + 0x2b7a0 +
           (((EditorActionState *)(editor + 0x2b000))->actionRecordIndex) * 12),
          0, 4, 7);
    }
    }
    break;
  case 0x6:
    if (((EditorActionState *)(editor + 0x2b000))->selectedY !=
        ClampUnsigned_021e389c(ReadRuleBits(actionRecords + actionOffset, 7, 3), 0,
                        1)) {
      M2C_FIELD(editor, s8 *, 0x2B7F2) = 1;
    }
    WriteRuleBits(actionRecords + actionOffset, 7, 3,
                    ((EditorActionState *)(editor + 0x2b000))->selectedY);
    break;
  case 0x5:
    if (((EditorActionState *)(editor + 0x2b000))->selectedY !=
        ClampUnsigned_021e389c(ReadRuleBits(actionRecords + actionOffset, 4, 3), 0,
                        1)) {
      M2C_FIELD(editor, s8 *, 0x2B7F2) = 1;
    }
    WriteRuleBits(actionRecords + actionOffset, 4, 3,
                    ((EditorActionState *)(editor + 0x2b000))->selectedY);
    break;
  case 0x7:
    WriteRuleBits(actionRecords + actionOffset, 0xA, 3,
                    ((EditorActionState *)(editor + 0x2b000))->selectedY);
    break;
  case 0x8:
  case 0x9:
  case 0xB:
    CallWriteRuleBits(actionRecords + actionOffset, 0x11, 0xA,
                    ((EditorActionState *)(editor + 0x2b000))->left);
    CallWriteRuleBits(actionRecords + actionOffset, 0x1B, 0xA,
                    ((EditorActionState *)(editor + 0x2b000))->top);
    CallWriteRuleBits(actionRecords + actionOffset, 0x25, 0xA,
                    ((EditorActionState *)(editor + 0x2b000))->right);
    CallWriteRuleBits(actionRecords + actionOffset, 0x2F, 0xA,
                    ((EditorActionState *)(editor + 0x2b000))->bottom);
    ((EditorActionState *)(editor + 0x2b000))->savedLeft =
        (s16)((EditorActionState *)(editor + 0x2b000))->left;
    ((EditorActionState *)(editor + 0x2b000))->savedTop =
        (s16)((EditorActionState *)(editor + 0x2b000))->top;
    ((EditorActionState *)(editor + 0x2b000))->savedRight =
        (s16)((EditorActionState *)(editor + 0x2b000))->right;
    ((EditorActionState *)(editor + 0x2b000))->savedBottom =
        (s16)((EditorActionState *)(editor + 0x2b000))->bottom;
    break;
  case 0xA:
    WriteRuleBits(actionRecords + actionOffset, 0xD, 4,
                    ((EditorActionState *)(editor + 0x2b000))->selectedObject);
    break;
  case 0xC:
    CopyCurrentEditorCellData(editor);
    break;
  case 0xE:
    if ((((EditorActionState *)(editor + 0x2b000))->selectedX + 1) !=
        ClampUnsigned_021e389c(ReadRuleBits(record, 0, 4), 0, 6)) {
      M2C_FIELD(editor, s8 *, 0x2B7F2) = 1;
    }
    WriteRuleBits(record, 0, 4,
                    ((EditorActionState *)(editor + 0x2b000))->selectedX + 1);
    break;
  case 0xF:
    if (((EditorActionState *)(editor + 0x2b000))->selectedY !=
        ClampUnsigned_021e389c(ReadRuleBits(record, 4, 2), 0, 1)) {
      M2C_FIELD(editor, s8 *, 0x2B7F2) = 1;
    }
    WriteRuleBits(record, 4, 2,
                    ((EditorActionState *)(editor + 0x2b000))->selectedY);
    break;
  case 0x10:
    if (((EditorActionState *)(editor + 0x2b000))->selectedY !=
        ClampUnsigned_021e389c(ReadRuleBits(record, 4, 8), 0, 1)) {
      M2C_FIELD(editor, s8 *, 0x2B7F2) = 1;
    }
    WriteRuleBits(record, 4, 8,
                    ((EditorActionState *)(editor + 0x2b000))->selectedY);
    break;
  case 0x11:
    CallWriteRuleBits(record, 0xC, 8,
                    ((EditorActionState *)(editor + 0x2b000))->left);
    CallWriteRuleBits(record, 0x14, 8,
                    ((EditorActionState *)(editor + 0x2b000))->right);
    break;
  case 0x12:
    if (((EditorActionState *)(editor + 0x2b000))->selectedY !=
        ClampUnsigned_021e389c(ReadRuleBits(record, 4, 2), 0, 1)) {
      M2C_FIELD(editor, s8 *, 0x2B7F2) = 1;
    }
    WriteRuleBits(record, 4, 2,
                    ((EditorActionState *)(editor + 0x2b000))->selectedY);
    break;
  case 0x13:
    if (((EditorActionState *)(editor + 0x2b000))->selectedY !=
        ClampUnsigned_021e389c(ReadRuleBits(record, 0x32, 2), 0, 1)) {
      M2C_FIELD(editor, s8 *, 0x2B7F2) = 1;
    }
    WriteRuleBits(record, 0x32, 2,
                    ((EditorActionState *)(editor + 0x2b000))->selectedY);
    break;
  case 0x14:
    if (((EditorActionState *)(editor + 0x2b000))->selectedY !=
        ClampUnsigned_021e389c(ReadRuleBits(record, 0x32, 2), 0, 1)) {
      M2C_FIELD(editor, s8 *, 0x2B7F2) = 1;
    }
    WriteRuleBits(record, 0x32, 2,
                    ((EditorActionState *)(editor + 0x2b000))->selectedY);
    break;
  case 0x15:
    WriteRuleBits(record, 6, 4,
                    ((EditorActionState *)(editor + 0x2b000))->selectedObject);
    break;
  case 0x16:
    CallWriteRuleBits(record, 0xA, 0xA,
                    ((EditorActionState *)(editor + 0x2b000))->left);
    CallWriteRuleBits(record, 0x14, 0xA,
                    ((EditorActionState *)(editor + 0x2b000))->top);
    CallWriteRuleBits(record, 0x1E, 0xA,
                    ((EditorActionState *)(editor + 0x2b000))->right);
    CallWriteRuleBits(record, 0x28, 0xA,
                    ((EditorActionState *)(editor + 0x2b000))->bottom);
    break;
  case 0x17:
    WriteRuleBits(record, 0xC, 4,
                    ((EditorActionState *)(editor + 0x2b000))->selectedObject);
    break;
  case 0x18:
    WriteRuleBits(record, 0x10, 8,
                    ((EditorActionState *)(editor + 0x2b000))->selectedY);
    break;
  case 0x19:
    if (((EditorActionState *)(editor + 0x2b000))->selectedY !=
        ClampUnsigned_021e389c(ReadRuleBits(record, 4, 8), 0, 1)) {
      M2C_FIELD(editor, s8 *, 0x2B7F2) = 1;
    }
    WriteRuleBits(record, 4, 8,
                    ((EditorActionState *)(editor + 0x2b000))->selectedY);
    break;
  case 0x1A:
    WriteRuleBits(record, 0xC, 8,
                    ((EditorActionState *)(editor + 0x2b000))->selectedItem);
    break;
  case 0x1B:
    if (((EditorActionState *)(editor + 0x2b000))->selectedX !=
        ClampUnsigned_021e389c(ReadRuleBits(record, 4, 8), 0, 5)) {
      M2C_FIELD(editor, s8 *, 0x2B7F2) = 1;
    }
    WriteRuleBits(record, 4, 8,
                    ((EditorActionState *)(editor + 0x2b000))->selectedX);
    break;
  case 0x1C:
    ((EditorActionState *)(editor + 0x2b000))->actionRecordIndex = 0;
    if (((EditorActionState *)(editor + 0x2b000))->selectionFlag == 0) {
      CopyCurrentEditorCellData(editor);
    }
    break;
  case 0x1E:
    if ((((EditorActionState *)(editor + 0x2b000))->selectedX + 1) !=
        ClampUnsigned_021e389c(ReadRuleBits(actionRecords + actionOffset, 0, 4), 0,
                        7)) {
      M2C_FIELD(editor, s8 *, 0x2B7F2) = 1;
    }
    WriteRuleBits(actionRecords + actionOffset, 0, 4,
                    ((EditorActionState *)(editor + 0x2b000))->selectedX + 1);
    break;
  case 0x1F:
    if (((EditorActionState *)(editor + 0x2b000))->selectedX !=
        ClampUnsigned_021e389c(ReadRuleBits(actionRecords + actionOffset, 4, 4), 0,
                        5)) {
      M2C_FIELD(editor, s8 *, 0x2B7F2) = 1;
    }
    WriteRuleBits(actionRecords + actionOffset, 4, 4,
                    ((EditorActionState *)(editor + 0x2b000))->selectedX);
    break;
  case 0x20:
    if (((EditorActionState *)(editor + 0x2b000))->selectedY !=
        ClampUnsigned_021e389c(ReadRuleBits(actionRecords + actionOffset, 8, 2), 0,
                        1)) {
      M2C_FIELD(editor, s8 *, 0x2B7F2) = 1;
    }
    WriteRuleBits(actionRecords + actionOffset, 8, 2,
                    ((EditorActionState *)(editor + 0x2b000))->selectedY);
    break;
  case 0x21:
    if (((EditorActionState *)(editor + 0x2b000))->selectedY !=
        ClampUnsigned_021e389c(ReadRuleBits(actionRecords + actionOffset, 0xA, 2),
                        0, 1)) {
      M2C_FIELD(editor, s8 *, 0x2B7F2) = 1;
    }
    WriteRuleBits(actionRecords + actionOffset, 0xA, 2,
                    ((EditorActionState *)(editor + 0x2b000))->selectedY);
    break;
  case 0x22:
    CallWriteRuleBits(actionRecords + actionOffset, 0x10, 0xA,
                    ((EditorActionState *)(editor + 0x2b000))->left);
    CallWriteRuleBits(actionRecords + actionOffset, 0x1A, 0xA,
                    ((EditorActionState *)(editor + 0x2b000))->top);
    break;
  case 0x23:
    WriteRuleBits(actionRecords + actionOffset, 0xC, 4,
                    ((EditorActionState *)(editor + 0x2b000))->selectedObject);
    break;
  case 0x24:
    CallWriteRuleBits(actionRecords + actionOffset, 0x10, 0xA,
                    ((EditorActionState *)(editor + 0x2b000))->left);
    CallWriteRuleBits(actionRecords + actionOffset, 0x1A, 0xA,
                    ((EditorActionState *)(editor + 0x2b000))->top);
    break;
  case 0x25:
    if (((EditorActionState *)(editor + 0x2b000))->selectedY !=
        ClampUnsigned_021e389c(ReadRuleBits(actionRecords + actionOffset, 0x24, 2),
                        0, 2)) {
      M2C_FIELD(editor, s8 *, 0x2B7F2) = 1;
    }
    WriteRuleBits(actionRecords + actionOffset, 0x24, 2,
                    ((EditorActionState *)(editor + 0x2b000))->selectedY);
    break;
  case 0x26:
    CallWriteRuleBits(actionRecords + actionOffset, 0x26, 0xA,
                    ((EditorActionState *)(editor + 0x2b000))->left);
    CallWriteRuleBits(actionRecords + actionOffset, 0x30, 0xA,
                    ((EditorActionState *)(editor + 0x2b000))->top);
    break;
  case 0x27:
    WriteRuleBits(actionRecords + actionOffset, 0x3A, 4,
                    ((EditorActionState *)(editor + 0x2b000))->f178204);
    break;
  case 0x28:
    WriteRuleBits(actionRecords + actionOffset, 0x3E, 3,
                    ((EditorActionState *)(editor + 0x2b000))->selectedChoice);
    break;
  case 0x29:
    if (((EditorActionState *)(editor + 0x2b000))->selectedY !=
        ClampUnsigned_021e389c(ReadRuleBits(actionRecords + actionOffset, 8, 4), 0,
                        1)) {
      M2C_FIELD(editor, s8 *, 0x2B7F2) = 1;
    }
    WriteRuleBits(actionRecords + actionOffset, 8, 4,
                    ((EditorActionState *)(editor + 0x2b000))->selectedY);
    break;
  case 0x2A:
    if (((EditorActionState *)(editor + 0x2b000))->selectedY !=
        ClampUnsigned_021e389c(ReadRuleBits(actionRecords + actionOffset, 0xC, 3),
                        0, 1)) {
      M2C_FIELD(editor, s8 *, 0x2B7F2) = 1;
    }
    WriteRuleBits(actionRecords + actionOffset, 0xC, 3,
                    ((EditorActionState *)(editor + 0x2b000))->selectedY);
    break;
  case 0x2B:
    WriteRuleBits(actionRecords + actionOffset, 0xF, 3,
                    ((EditorActionState *)(editor + 0x2b000))->selectedY);
    break;
  case 0x2C:
  case 0x2D:
  case 0x2F:
    CallWriteRuleBits(actionRecords + actionOffset, 0x16, 0xA,
                    ((EditorActionState *)(editor + 0x2b000))->left);
    CallWriteRuleBits(actionRecords + actionOffset, 0x20, 0xA,
                    ((EditorActionState *)(editor + 0x2b000))->top);
    CallWriteRuleBits(actionRecords + actionOffset, 0x2A, 0xA,
                    ((EditorActionState *)(editor + 0x2b000))->right);
    CallWriteRuleBits(actionRecords + actionOffset, 0x34, 0xA,
                    ((EditorActionState *)(editor + 0x2b000))->bottom);
    break;
  case 0x2E:
    WriteRuleBits(actionRecords + actionOffset, 0x12, 4,
                    ((EditorActionState *)(editor + 0x2b000))->selectedObject);
    break;
  case 0x30:
    WriteRuleBits(actionRecords + actionOffset, 8, 4,
                    ((EditorActionState *)(editor + 0x2b000))->selectedObject);
    break;
  case 0x31:
    WriteRuleBits(actionRecords + actionOffset, 8, 4,
                    ((EditorActionState *)(editor + 0x2b000))->selectedX);
    break;
  case 0x32:
    WriteRuleBits(actionRecords + actionOffset, 0xC, 3,
                    ((EditorActionState *)(editor + 0x2b000))->selectedY);
    break;
  case 0x33:
    CallWriteRuleBits(actionRecords + actionOffset, 0xF, 0xA,
                    ((EditorActionState *)(editor + 0x2b000))->left);
    CallWriteRuleBits(actionRecords + actionOffset, 0x19, 0xA,
                    ((EditorActionState *)(editor + 0x2b000))->top);
    CallWriteRuleBits(actionRecords + actionOffset, 0x23, 0xA,
                    ((EditorActionState *)(editor + 0x2b000))->right);
    CallWriteRuleBits(actionRecords + actionOffset, 0x2D, 0xA,
                    ((EditorActionState *)(editor + 0x2b000))->bottom);
    break;
  case 0x34:
    WriteRuleBits(actionRecords + actionOffset, 0x37, 3,
                    ((EditorActionState *)(editor + 0x2b000))->selectedChoice);
    break;
  case 0x35:
    WriteRuleBits(actionRecords + actionOffset, 8, 4,
                    ((EditorActionState *)(editor + 0x2b000))->selectedObject);
    break;
  case 0x36:
    CallWriteRuleBits(actionRecords + actionOffset, 0xC, 0xA,
                    ((EditorActionState *)(editor + 0x2b000))->left);
    CallWriteRuleBits(actionRecords + actionOffset, 0x16, 0xA,
                    ((EditorActionState *)(editor + 0x2b000))->top);
    break;
  case 0x37:
    WriteRuleBits(actionRecords + actionOffset, 0x20, 0xA,
                    ((EditorActionState *)(editor + 0x2b000))->selectedChoice);
    break;
  case 0x38:
    WriteRuleBits(actionRecords + actionOffset, 4, 8,
                    ((EditorActionState *)(editor + 0x2b000))->selectedY);
    break;
  case 0x39:
    if (((EditorActionState *)(editor + 0x2b000))->selectedY !=
        ClampUnsigned_021e389c(ReadRuleBits(actionRecords + actionOffset, 4, 8), 0,
                        1)) {
      M2C_FIELD(editor, s8 *, 0x2B7F2) = 1;
    }
    WriteRuleBits(actionRecords + actionOffset, 4, 8,
                    ((EditorActionState *)(editor + 0x2b000))->selectedY);
    break;
  case 0x3A:
    WriteRuleBits(actionRecords + actionOffset, 0xC, 8,
                    ((EditorActionState *)(editor + 0x2b000))->selectedItem);
    if (GetObjectAnimationByte16(
            M2C_FIELD(&target_021cad24, s32 *, 0xB2C),
            ((EditorActionState *)(editor + 0x2b000))->objectIndex,
            ((EditorActionState *)(editor + 0x2b000))->selectedItem) == 1) {
    case 0x3B:
      WriteRuleBits(actionRecords + actionOffset, 0x14, 8,
                      ((EditorActionState *)(editor + 0x2b000))->option);
      WriteRuleBits(actionRecords + actionOffset, 0x1C, 8,
                      ((EditorActionState *)(editor + 0x2b000))->choice);
    }
    break;
  case 0x3C:
    if (((EditorActionState *)(editor + 0x2b000))->selectedX !=
        ClampUnsigned_021e389c(ReadRuleBits(actionRecords + actionOffset, 4, 8), 0,
                        7)) {
      M2C_FIELD(editor, s8 *, 0x2B7F2) = 1;
    }
    WriteRuleBits(actionRecords + actionOffset, 4, 8,
                    ((EditorActionState *)(editor + 0x2b000))->selectedX);
    break;
  case 0x3D:
    WriteRuleBits(actionRecords + actionOffset, 0xC, 8,
                    ((EditorActionState *)(editor + 0x2b000))->selectedX);
    break;
  case 0x3E:
    WriteRuleBits(actionRecords + actionOffset, 4, 8,
                    ((EditorActionState *)(editor + 0x2b000))->selectedX);
    break;
  case 0x3F:
    CopyCurrentEditorCellData(editor);
    break;
  case 0x44:
    CopyCurrentEditorCellData(editor);
    break;
  case 0x42:
    WriteRuleBits(optionData + recordIndex, 4, 4,
                    ((EditorActionState *)(editor + 0x2b000))->selectedObject);
    break;
  case 0x43:
    WriteRuleBits(optionData + recordIndex, 0, 4,
                    ((EditorActionState *)(editor + 0x2b000))->selectedY + 1);
    break;
  }
  temp_r0_4 = ((EditorActionState *)(editor + 0x2b000))->mode;
  switch (temp_r0_4) {
  default:
    break;
  case 0x4:
  case 0x7:
  case 0xE:
  case 0x10:
  case 0x11:
  case 0x12:
  case 0x13:
  case 0x14:
  case 0x16:
  case 0x17:
  case 0x18:
  case 0x19:
  case 0x1A:
  case 0x1B:
  case 0x1D:
  case 0x1E:
  case 0x1F:
  case 0x20:
  case 0x21:
  case 0x22:
  case 0x24:
  case 0x25:
  case 0x26:
  case 0x27:
  case 0x28:
  case 0x29:
  case 0x2A:
  case 0x2B:
  case 0x2C:
  case 0x2D:
  case 0x2F:
  case 0x31:
  case 0x32:
  case 0x33:
  case 0x34:
  case 0x36:
  case 0x37:
  case 0x38:
  case 0x39:
  case 0x3B:
  case 0x3D:
  case 0x3E:
  case 0x43:
    PositionEditorPanel_0220421c(editor, target_020bfc00);
    break;
  case 0x3:
  case 0x3A:
    PositionEditorPanel_0220421c(editor, target_020bfc00);
    break;
  case 0x5:
    PositionEditorPanel_0220421c(editor, target_020bfc00);
    break;
  case 0x6:
    PositionEditorPanel_0220421c(editor, target_020bfc00);
    break;
  case 0xC:
  case 0x3F:
    PositionEditorPanel_0220421c(editor, target_020bfc00);
    ClearEditorActionHighlights(editor);
    ClearEditorControlsDirtyFlag(editor);
    InvalidateEditorListItems(editor);
    ReleaseHandle_0208c230(editor + 0x29E8, 8);
    break;
  case 0x44:
    PositionEditorPanel_0220421c(editor, target_020bfc00);
    ClearEditorControlsDirtyFlag(editor);
    InvalidateEditorListItems(editor);
    break;
  case 0x1C:
    PositionEditorPanel_0220421c(editor, target_020bfc00);
    InvalidateEditorListItems(editor);
    if (((EditorActionState *)(editor + 0x2b000))->selectionFlag == 0) {
      ClearEditorControlsDirtyFlag(editor);
      M2C_FIELD(editor, u8 *, 0xF0BC) =
          (u8)(M2C_FIELD(editor, u8 *, 0xF0BC) & ~1);
      AnimateEditorSlotControlMove(editor, 1, 3);
      M2C_FIELD(editor, u8 *, 0xEF4C) =
          (u8)(M2C_FIELD(editor, u8 *, 0xEF4C) & ~1);
      ReleaseHandle_0208c230(editor + 0x29E8, 8);
    }
    break;
  case 0xF:
    PositionEditorPanel_0220421c(editor, target_020bfc00);
    break;
  }
  temp_r0_5 = ((EditorActionState *)(editor + 0x2b000))->mode;
  switch (temp_r0_5) {
  case 12:
  case 28:
  case 63:
  case 68:
    SetAnimationActive(editor + 0x41C8, 0);
    SetAnimationActive(editor + 0x4338, 0);
    SetAnimationActive(editor + 0x44A8, 0);
  }
  SetAnimationActive(editor + 0x3D78, 0);
  SetAnimationActive(editor + 0x3EE8, 0);
  temp_r0_6 = ((EditorActionState *)(editor + 0x2b000))->mode;
  switch (temp_r0_6) {
  case 46:
  case 0x15:
  case 0x17:

  case 0x42:
  case 0x35:
  case 0x30:
  case 0x23:
  case 0xA:
    MoveWidgetToAbsolutePositionAlt(editor + 0xD8D0, 0x100, GetEditorToolbarOffset(editor), 8, 4);
    SetAnimationCallback(editor + 0xD8D0, 0, target_020bfc00);
    break;
  }
  ResetEditorIdleTimer(editor);
}
