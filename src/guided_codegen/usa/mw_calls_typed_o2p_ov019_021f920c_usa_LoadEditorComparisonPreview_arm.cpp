/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadEditorComparisonPreview ov019_021f920c_usa_LoadEditorComparisonPreview
#define SetControlVisibility target_0200ea20
#define UpdateEditorObjectAnimationRecord target_02032fd8
#define ClampUnsigned_021e389c target_021e389c
#define ReadRuleBits target_0202d690
#define UpdateEditorAnimationE8 target_02011910
#define SetWidgetPosition target_0200e560
#define CheckObjectOrder target_02031b7c
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef int s32;
typedef unsigned u32;
#define M2C_FIELD(ptr, t, k) (*(t)((u8 *)(ptr) + (k)))
extern "C" {
extern u8 *target_021cb850;
extern MemberCallbackRecord target_0220b5e0[];
void UpdateEditorAnimationE8(u8 *), UpdateEditorObjectAnimationRecord(u8 *, u8 *, int),
    SetWidgetPosition(u8 *, short, short), SetControlVisibility(u8 *, int);
int CheckObjectOrder(u8 *, int, int), ClampUnsigned_021e389c(int, int, int),
    ReadRuleBits(int, int, int);
}
static inline MemberCallbackRecord callback(int n) {
  MemberCallbackRecord c = target_0220b5e0[n];
  c.encodedThisAdjustment -= 112;
  return c;
}
struct ComparisonPanel {
  u8 gap177968[1840];
  int mode;
  u8 gap178024[52];
  int objectIndex;
  u8 gap178156[128];
  int actionRecordIndex;
  u8 gap178168[8];
  int f178168;
  int f178172;
  u8 gap178240[64];
  int previewX;
  int previewY;
};

extern "C" void LoadEditorComparisonPreview(u8 *editor) {
  s16 frame;
  s32 mode;
  s32 previewY;
  s32 previewX;
  s32 otherObject;

  ((ComparisonPanel *)(editor + 0x2b000))->previewX = 0;
  ((ComparisonPanel *)(editor + 0x2b000))->previewY = 0;
  UpdateEditorAnimationE8(editor + 0xF448);
  u8 **const model = &target_021cb850;
  UpdateEditorObjectAnimationRecord(editor + 0xF5B8, (*model),
                  ((ComparisonPanel *)(editor + 0x2b000))->objectIndex);
  M2C_FIELD(editor, s32 *, 0xF6A8) =
      (s32)((ComparisonPanel *)(editor + 0x2b000))->f178168;
  M2C_FIELD(editor, s32 *, 0xF6AC) =
      (s32)((ComparisonPanel *)(editor + 0x2b000))->f178172;
  previewX = ((ComparisonPanel *)(editor + 0x2b000))->previewX;
  previewY = ((ComparisonPanel *)(editor + 0x2b000))->previewY;
  SetWidgetPosition(editor + 0xf5b8, (s16)(previewX / 4096),
                  (s16)(previewY / 4096));
  mode = ((ComparisonPanel *)(editor + 0x2b000))->mode;
  switch (mode) {
  case 0x27:
    M2C_FIELD(editor, s16 *, 0xF5CC) = 0x60;
    M2C_FIELD(editor, s16 *, 0xF5CE) = 0x40;
    SetControlVisibility(editor + 0xF6D0, 0U);
    break;
  case 0x28:
    if (ClampUnsigned_021e389c(
            ReadRuleBits(
                (((ComparisonPanel *)(editor + 0x2b000))->actionRecordIndex *
                 0xC) +
                    (s32)(editor + 0x2B7A0),
                0x24, 2),
            0, 2) == 2) {
      M2C_FIELD(editor, s16 *, 0xF5CC) = 0x2E;
      M2C_FIELD(editor, s16 *, 0xF5CE) = 0x40;
      SetControlVisibility(editor + 0xF6D0, 0U);
    } else {
      M2C_FIELD(editor, s16 *, 0xF5CC) = 0x60;
      M2C_FIELD(editor, s16 *, 0xF5CE) = 0x40;
      SetControlVisibility(editor + 0xF6D0, 0U);
    }
    break;
  case 0x37:
    otherObject = ClampUnsigned_021e389c(
        ReadRuleBits(
            (((ComparisonPanel *)(editor + 0x2b000))->actionRecordIndex * 0xC) +
                (s32)(editor + 0x2B7A0),
            8, 4),
        0, 0xE);
    M2C_FIELD(editor, s16 *, 0xF5CC) = 0x28;
    M2C_FIELD(editor, s16 *, 0xF5CE) = 0x40;
    UpdateEditorObjectAnimationRecord(editor + 0xF6D0, (*model), otherObject);
    M2C_FIELD(editor, s16 *, 0xF6E4) = 0x98;
    M2C_FIELD(editor, s16 *, 0xF6E6) = 0x40;
    SetControlVisibility(editor + 0xF6D0, 1U);
    if (CheckObjectOrder((*model),
                        ((ComparisonPanel *)(editor + 0x2b000))->objectIndex,
                        otherObject) != 0) {
      frame = 3;
    } else {
      frame = 2;
    }
    M2C_FIELD(editor, s16 *, 0xF7A4) = frame;
    M2C_FIELD(editor, s8 *, 0xF7BC) = 0;
    break;
  }
  M2C_FIELD(editor, s32 *, 0xF37C) = 0;
  *(MemberCallbackRecord *)(editor + 0xf3cc) = callback(76);
}
