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
int target_02001c50(u8 *, int);
int target_02005b84(u8 *, int);
int target_02005be0(u8 *, int);
int target_0200c084(u8 *, int);
int target_0200c250(u8 *, int, int);
int target_0200c3cc(void *, int);
int target_0200e4a4(u8 *);
int target_0200ea20(u8 *, int);
int target_0200ef78(u8 *, u8 *);
int target_0202d610(u8 *, int, int, int);
int target_0202d690(u8 *, int, int);
int target_0202d6f8(u8 *, int, int);
int target_0202de9c(u8 *);
int target_02030a34(u8 *, int, int);
int target_02030ad8(u8 *, int);
int target_02030f94(u8 *, int);
void target_02038290(u8 *, int, MemberCallbackRecord, MemberCallbackRecord,
                     MemberCallbackRecord, MemberCallbackRecord,
                     MemberCallbackRecord);
int target_020388fc(u8 *, u8 *, int, int, int, int, int, int);
int target_02039dbc();
extern int target_021a2760;
extern int target_021a2c24;
extern u8 *target_021cb850;
int target_021e389c(int, int, int);
int target_021f6a54(u8 *);
int target_021f7370(u8 *);
int target_021f73c0(u8 *);
int target_021f7418(u8 *);
int target_021f7684(u8 *);
int target_021f77a8(u8 *);
int target_021f7d38(u8 *);
int target_021fab54(u8 *);
int target_021fd4e8(u8 *);
int target_021fde10(u8 *, int);
int target_021fe0d0(u8 *, int);
int target_021ffe5c(u8 *, int);
int target_0220044c(u8 *, int);
int target_02203498(u8 *, u8 *, int, int);
int target_02203680(u8 *);
int target_02204418(u8 *);
int target_02206328(u8 *, int);
int target_02206380(u8 *, int);
int target_022063dc(u8 *);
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

extern "C" void ov019_021ec05c_usa_OpenEditorModePanel(u8 *editor, u8 *panel) {

  s32 mode;

  u8 *objectRecord;
  s32 selected;
  s32 nextMode;
  s32 sound;
  s8 optionFlag;
  u8 enabled;

  *(MemberCallbackRecord *)(panel + 0x5C) = target_020bfc00;
  *(MemberCallbackRecord *)(panel + 0xB4) = target_020bfc00;
  target_0200ea20(panel, 0);
  u8 **const model = &target_021cb850;
  objectRecord =
      (((EditorModeState *)(editor + 0x2b000))->objectIndex * 0x2D0) +
      ((*model) + 0xBB89);
  target_0200ea20(editor + 0x11C80, 0);
  target_02005be0(editor + 0x29E0, 0);
  mode = ((EditorModeState *)(editor + 0x2b000))->mode;
  switch (mode) {
  case 0x0:
    if (target_02030a34((*model),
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
      target_021fd4e8(editor);
      target_0202d610(
          editor + 0x2B770 +
              (((EditorModeState *)(editor + 0x2b000))->recordIndex * 8),
          0, 4, 0);
      target_0202d610(
          editor + 0x2b7a0 +
              ((EditorModeState *)(editor + 0x2b000))->actionRecordIndex * 12,
          0, 4, 4);
      target_0202d610(
          editor + 0x2b7a0 +
              ((EditorModeState *)(editor + 0x2b000))->actionRecordIndex * 12,
          4, 8, 0);
      target_0202d610(
          editor + 0x2b7a0 +
              ((EditorModeState *)(editor + 0x2b000))->actionRecordIndex * 12,
          0xC, 8, 4);
      target_0202d610(
          editor + 0x2b7a0 +
              ((EditorModeState *)(editor + 0x2b000))->actionRecordIndex * 12,
          0x14, 8, 2);
      target_0202d610(
          editor + 0x2b7a0 +
              ((EditorModeState *)(editor + 0x2b000))->actionRecordIndex * 12,
          0x1C, 8, 2);
      if (target_021a2c24 == 4) {
        if (target_021e389c(target_0202d690((editor + 0x2B7A0), 0x44, 2), 0,
                            2) == 1) {
          target_0202d610(editor + 0x2B7A0, 0x44, 2, 2);
        }
        if (target_021e389c(target_0202d690((editor + 0x2B7AC), 0x44, 2), 0,
                            2) == 1) {
          target_0202d610(editor + 0x2B7AC, 0x44, 2, 2);
        }
      }
      ((EditorModeState *)(editor + 0x2b000))->f178164 = -1U;
      ((EditorModeState *)(editor + 0x2b000))->option = 2U;
      ((EditorModeState *)(editor + 0x2b000))->choice = 2U;
      ((EditorModeState *)(editor + 0x2b000))->f178176 = 0x60;
      ((EditorModeState *)(editor + 0x2b000))->f178178 = 0x40;
      M2C_FIELD(editor, u8 *, 0x58) =
          (u8)(M2C_FIELD(editor, u8 *, 0x58) & ~0x80);
      target_020388fc(editor, editor + 0x29C4,
                      target_0200c3cc(&target_021a2760, 0x140000), 0x280, 0,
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
        target_02038290(editor, 0, c82, c81, target_020bfc00, c80,
                        target_020bfc00);
      }
      target_0200e4a4(editor + 0x3648);
      return;
    }
    ((EditorModeState *)(editor + 0x2b000))->slotIndex = 0;
    ((EditorModeState *)(editor + 0x2b000))->recordIndex = 0;
    ((EditorModeState *)(editor + 0x2b000))->actionRecordIndex = 0;
    target_021fd4e8(editor);
    ((EditorModeState *)(editor + 0x2b000))->f178164 =
        target_021e389c(target_0202d690(objectRecord + 0x30, 0xC, 8), 0, 3);
    ((EditorModeState *)(editor + 0x2b000))->option =
        target_021e389c(target_0202d690(objectRecord + 0x30, 0x14, 8), 0, 2);
    ((EditorModeState *)(editor + 0x2b000))->choice =
        target_021e389c(target_0202d690(objectRecord + 0x30, 0x1C, 8), 0, 4);
    ((EditorModeState *)(editor + 0x2b000))->f178176 =
        target_0202d6f8(objectRecord + 0x3C, 0x11, 0xA);
    ((EditorModeState *)(editor + 0x2b000))->f178178 =
        target_0202d6f8(objectRecord + 0x3C, 0x1B, 0xA);
    target_02204418(editor);
    target_0200ea20(editor + 0x15158, 1);
    target_0200ef78(
        editor + 0x15158,
        (u8 *)((((EditorModeState *)(editor + 0x2b000))->slotIndex * 0x170) +
               (s32)(editor + 0x148B8)));
    target_02203498(editor, editor + 0x147E0, 0, 0);
    if (target_022063dc(editor) == 0) {
      target_0200c250(
          editor + 0x5FE90, 2,
          target_02030f94(
              (*model), ((EditorModeState *)(editor + 0x2b000))->objectIndex));
      target_0200c084(editor + 0x5FE90,
                      target_0200c3cc(&target_021a2760, 0x150004));
    }
    ((EditorModeState *)(editor + 0x2b000))->nextMode = 1;
    target_02001c50(editor + 0x2B730, 0);
    target_021f6a54(editor);
    target_021f7d38(editor);
    target_021fab54(editor);
    if (target_02039dbc() != 0) {
      target_02005b84(editor + 0x29E8, 0x16A);
      return;
    }
    return;
  case 0x1:
    ((EditorModeState *)(editor + 0x2b000))->recordIndex = 0;
    ((EditorModeState *)(editor + 0x2b000))->actionRecordIndex = 0;
    ((EditorModeState *)(editor + 0x2b000))->enabledFlag = 1U;
    ((EditorModeState *)(editor + 0x2b000))->f178164 =
        target_021e389c(target_0202d690(objectRecord + 0x30, 0xC, 8), 0, 3);
    ((EditorModeState *)(editor + 0x2b000))->option =
        target_021e389c(target_0202d690(objectRecord + 0x30, 0x14, 8), 0, 2);
    ((EditorModeState *)(editor + 0x2b000))->choice =
        target_021e389c(target_0202d690(objectRecord + 0x30, 0x1C, 8), 0, 4);
    ((EditorModeState *)(editor + 0x2b000))->f178176 =
        target_0202d6f8(objectRecord + 0x3C, 0x11, 0xA);
    ((EditorModeState *)(editor + 0x2b000))->f178178 =
        target_0202d6f8(objectRecord + 0x3C, 0x1B, 0xA);
    if (((EditorModeState *)(editor + 0x2b000))->slotIndex == 0) {
      ((EditorModeState *)(editor + 0x2b000))->selectionFlag = 0;
      ((EditorModeState *)(editor + 0x2b000))->optionFlag = 0;
      ((EditorModeState *)(editor + 0x2b000))->changedFlag = 0;
      ((EditorModeState *)(editor + 0x2b000))->actionIndex = 6;
      if (target_021a2c24 == 4) {
        if (target_021e389c(target_0202d690((editor + 0x2B7A0), 0x44, 2), 0,
                            2) == 1) {
          ((EditorModeState *)(editor + 0x2b000))->changedFlag = 1;
          target_0202d610(editor + 0x2B7A0, 0x44, 2, 2);
        }
        if (target_021e389c(target_0202d690((editor + 0x2B7AC), 0x44, 2), 0,
                            2) == 1) {
          ((EditorModeState *)(editor + 0x2b000))->changedFlag = 1;
          target_0202d610(editor + 0x2B7AC, 0x44, 2, 2);
        }
      }
      target_021f7370(editor);
      target_021f7684(editor);
      ((EditorModeState *)(editor + 0x2b000))->nextMode = 3;
      target_02001c50(editor + 0x2B730, 0);
      target_0220044c(editor, 0);
      if (target_02039dbc() != 0) {
        target_02005b84(editor + 0x29E8, 0x169);
      }
    } else if (target_02030a34(
                   (*model),
                   ((EditorModeState *)(editor + 0x2b000))->objectIndex,
                   ((EditorModeState *)(editor + 0x2b000))->slotIndex) == 0) {
      ((EditorModeState *)(editor + 0x2b000))->selectionFlag = 1;
      ((EditorModeState *)(editor + 0x2b000))->optionFlag = 0;
      ((EditorModeState *)(editor + 0x2b000))->changedFlag = 0;
      ((EditorModeState *)(editor + 0x2b000))->recordIndex = 0;
      target_021f7370(editor);
      target_021f73c0(editor);
      ((EditorModeState *)(editor + 0x2b000))->nextMode = 0xE;
      target_02001c50(editor + 0x2B730, 0);
      target_021fe0d0(editor, 0);
      if (target_02039dbc() != 0) {
        target_02005b84(editor + 0x29E8, 0x16C);
      }
    } else {
      ((EditorModeState *)(editor + 0x2b000))->selectionFlag = 0;
      ((EditorModeState *)(editor + 0x2b000))->optionFlag = 0;
      ((EditorModeState *)(editor + 0x2b000))->changedFlag = 0;
      ((EditorModeState *)(editor + 0x2b000))->nextMode = 0xD;
      target_02001c50(editor + 0x2B730, 0);
      target_021fde10(editor, 0);
    }
    target_02203680(editor);
    return;
  case 0xD:
    ((EditorModeState *)(editor + 0x2b000))->selectionFlag = 0;
    ((EditorModeState *)(editor + 0x2b000))->optionFlag = 0;
    if ((s32)((EditorModeState *)(editor + 0x2b000))->actionIndex < 6) {
      selected = target_02206328(
          editor, ((EditorModeState *)(editor + 0x2b000))->actionIndex);
    } else {
      selected = target_02206380(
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
    target_021fd4e8(editor);
    if (target_021a2c24 == 4) {
      if (((EditorModeState *)(editor + 0x2b000))->enabledFlag != 0) {
        if (target_021e389c(
                target_0202d690(
                    (editor + 0x2B770 +
                     (((EditorModeState *)(editor + 0x2b000))->recordIndex *
                      8)),
                    0x34, 2),
                0, 2) == 1) {
          ((EditorModeState *)(editor + 0x2b000))->changedFlag = 1;
          target_0202d610(
              editor + 0x2B770 +
                  (((EditorModeState *)(editor + 0x2b000))->recordIndex * 8),
              0x34, 2, 2);
        }
      } else if (target_021e389c(
                     target_0202d690((((EditorModeState *)(editor + 0x2b000))
                                          ->actionRecordIndex *
                                      0xC) +
                                         (editor + 0x2B7A0),
                                     0x44, 2),
                     0, 2) == 1) {
        ((EditorModeState *)(editor + 0x2b000))->changedFlag = 1;
        target_0202d610(
            editor + 0x2b7a0 +
                ((EditorModeState *)(editor + 0x2b000))->actionRecordIndex * 12,
            0x44, 2, 2);
      }
    }
    ((EditorModeState *)(editor + 0x2b000))->f178164 =
        target_021e389c(target_0202d690(objectRecord + 0x30, 0xC, 8), 0, 3);
    ((EditorModeState *)(editor + 0x2b000))->option =
        target_021e389c(target_0202d690(objectRecord + 0x30, 0x14, 8), 0, 2);
    ((EditorModeState *)(editor + 0x2b000))->choice =
        target_021e389c(target_0202d690(objectRecord + 0x30, 0x1C, 8), 0, 4);
    ((EditorModeState *)(editor + 0x2b000))->f178176 =
        target_0202d6f8(objectRecord + 0x3C, 0x11, 0xA);
    ((EditorModeState *)(editor + 0x2b000))->f178178 =
        target_0202d6f8(objectRecord + 0x3C, 0x1B, 0xA);
    if ((s32)((EditorModeState *)(editor + 0x2b000))->actionIndex < 6) {
      target_021f73c0(editor);
    } else {
      target_021f7418(editor);
    }
    if ((s32)((EditorModeState *)(editor + 0x2b000))->actionIndex < 6) {
      nextMode = 0xE;
    } else {
      nextMode = 0x1E;
    }
    ((EditorModeState *)(editor + 0x2b000))->nextMode = nextMode;
    target_02001c50(editor + 0x2B730, 0);
    target_021fe0d0(editor, 0);
    if ((s32)((EditorModeState *)(editor + 0x2b000))->actionIndex < 6) {
      sound = 0x16C;
    } else {
      sound = 0x16D;
    }
    if (target_02039dbc() != 0) {
      target_02005b84(editor + 0x29E8, sound);
      return;
    }
    break;
  case 0x40:
    if (target_02030ad8((*model),
                        ((EditorModeState *)(editor + 0x2b000))->slotIndex) ==
        0) {
      ((EditorModeState *)(editor + 0x2b000))->selectionFlag = 1;
      ((EditorModeState *)(editor + 0x2b000))->optionFlag = 0;
      ((EditorModeState *)(editor + 0x2b000))->changedFlag = 0;
      ((EditorModeState *)(editor + 0x2b000))->recordIndex = 0;
      target_021fd4e8(editor);
      target_021f77a8(editor);
      ((EditorModeState *)(editor + 0x2b000))->nextMode = 0x42;
      target_02001c50(editor + 0x2B730, 0);
      target_021ffe5c(editor, 0);
      return;
    }
    ((EditorModeState *)(editor + 0x2b000))->nextMode = 0x41;
    target_02001c50(editor + 0x2B730, 0);
    target_021fde10(editor, 0);
    return;
  case 0x41:
    ((EditorModeState *)(editor + 0x2b000))->selectionFlag = 0;
    if (((EditorModeState *)(editor + 0x2b000))->actionIndex ==
        target_0202de9c(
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
    target_021fd4e8(editor);
    ((EditorModeState *)(editor + 0x2b000))->nextMode = 0x42;
    target_02001c50(editor + 0x2B730, 0);
    target_021ffe5c(editor, 0);
    break;
  }
}
