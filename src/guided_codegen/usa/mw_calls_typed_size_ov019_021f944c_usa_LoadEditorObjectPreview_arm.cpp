/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadEditorObjectPreview ov019_021f944c_usa_LoadEditorObjectPreview
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define UpdateEditorObjectAnimationRecord target_02032fd8
#define GetObjectAnimationByte target_02030fec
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
extern "C" {
void SetEntryAnimation(u8 *, int, int);
int GetObjectAnimationByte(u8 *, int);
}

extern "C" void LoadEditorObjectPreview(u8 *editor) {

  s32 choice;
  s32 mode;

  s32 objectRecord;
  s32 useAlternateFrame;
  u32 objectIndex;
  u8 showSelection;
  u8 showObject;
  u8 showOption;

  mode = M2C_FIELD(editor, s32 *, 0x2B730);
  objectIndex = -1U;
  switch (mode) {
  case 0x18:
    choice = M2C_FIELD(editor, s32 *, 0x2B810);
    showSelection = 1;
    if ((choice != 1) && (choice != 2)) {
      showSelection = 0;
    }
    M2C_FIELD(editor, u8 *, 0xFE11) = showSelection;
    objectIndex = ClampUnsigned_021e389c(
        ReadRuleBits(
            (s32)(editor + 0x2B770 + (M2C_FIELD(editor, s32 *, 0x2B7E8) * 8)),
            0xC, 4),
        0U, 0xEU);
    break;
  case 0x38:
    if (M2C_FIELD(editor, s32 *, 0x2B810) == 0) {
      showObject = 1;
    } else {
      showObject = 0;
    }
    M2C_FIELD(editor, u8 *, 0xFE11) = showObject;
    objectIndex = M2C_FIELD(editor, u32 *, 0x2B768);
    break;
  case 0x43:
    if (M2C_FIELD(editor, s32 *, 0x2B810) == 0) {
      showOption = 1;
    } else {
      showOption = 0;
    }
    M2C_FIELD(editor, u8 *, 0xFE11) = showOption;
    objectIndex = ReadRuleBits(
        (s32)(editor + 0x2B848 + M2C_FIELD(editor, s32 *, 0x2B7E8)), 4, 4);
    break;
  }
  if (objectIndex != -1U) {
    SetControlVisibility(editor + 0xF7E8, 1);
    SetControlVisibility(editor + 0xFD10, 1);
    u8 **const model = &target_021cb850;
    UpdateEditorObjectAnimationRecord(editor + 0xfd10, (*model), objectIndex);
    objectRecord = (objectIndex * 0x2D0) + (s32)((*model) + 0xBB89);
    M2C_FIELD(editor, u32 *, 0xFE00) =
        ClampUnsigned_021e389c(ReadRuleBits(objectRecord + 0x30, 0x14, 8), 0U, 2U);
    M2C_FIELD(editor, u32 *, 0xFE04) =
        ClampUnsigned_021e389c(ReadRuleBits(objectRecord + 0x30, 0x1C, 8), 0U, 4U);
    SetEntryAnimation(editor + 0xF8C0, 0, GetObjectAnimationByte((*model), objectIndex));
    if (M2C_FIELD(editor, u8 *, 0xFE11) == 0) {
      useAlternateFrame = 1;
    } else {
      useAlternateFrame = 0;
    }
    SetEntryAnimation(editor + 0xFBA0, 0, useAlternateFrame);
    M2C_FIELD(editor, s32 *, 0xFC94) = 0;
    M2C_FIELD(editor, s32 *, 0xF7F4) = 0;
    MemberCallbackRecord c = target_0220b5e0[75];
    c.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0xf844) = c;
  }
}
