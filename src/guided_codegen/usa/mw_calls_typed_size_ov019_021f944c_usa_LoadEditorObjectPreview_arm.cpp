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
void target_02011910(u8 *), target_02032fd8(u8 *, u8 *, int),
    target_0200e560(u8 *, short, short), target_0200ea20(u8 *, int);
int target_02031b7c(u8 *, int, int), target_021e389c(int, int, int),
    target_0202d690(int, int, int);
}
extern "C" {
void target_02011960(u8 *, int, int);
int target_02030fec(u8 *, int);
}

extern "C" void ov019_021f944c_usa_LoadEditorObjectPreview(u8 *editor) {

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
    objectIndex = target_021e389c(
        target_0202d690(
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
    objectIndex = target_0202d690(
        (s32)(editor + 0x2B848 + M2C_FIELD(editor, s32 *, 0x2B7E8)), 4, 4);
    break;
  }
  if (objectIndex != -1U) {
    target_0200ea20(editor + 0xF7E8, 1);
    target_0200ea20(editor + 0xFD10, 1);
    u8 **const model = &target_021cb850;
    target_02032fd8(editor + 0xfd10, (*model), objectIndex);
    objectRecord = (objectIndex * 0x2D0) + (s32)((*model) + 0xBB89);
    M2C_FIELD(editor, u32 *, 0xFE00) =
        target_021e389c(target_0202d690(objectRecord + 0x30, 0x14, 8), 0U, 2U);
    M2C_FIELD(editor, u32 *, 0xFE04) =
        target_021e389c(target_0202d690(objectRecord + 0x30, 0x1C, 8), 0U, 4U);
    target_02011960(editor + 0xF8C0, 0, target_02030fec((*model), objectIndex));
    if (M2C_FIELD(editor, u8 *, 0xFE11) == 0) {
      useAlternateFrame = 1;
    } else {
      useAlternateFrame = 0;
    }
    target_02011960(editor + 0xFBA0, 0, useAlternateFrame);
    M2C_FIELD(editor, s32 *, 0xFC94) = 0;
    M2C_FIELD(editor, s32 *, 0xF7F4) = 0;
    MemberCallbackRecord c = target_0220b5e0[75];
    c.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0xf844) = c;
  }
}
