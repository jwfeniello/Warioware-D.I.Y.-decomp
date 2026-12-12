/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyEditorRecordSlot ov019_021e608c_usa_CopyEditorRecordSlot
#define gMessageBank target_021a2760
#define SetPromptTextImmediate target_02039814
#define MoveSpriteToObjectPos target_0200f144
#define SetEntryAnimation target_02011960
#define PositionEditorPanel_02204278 target_02204278
#define GetMessageString target_0200c3cc
#define ActivateButtonAndPlaySound target_02037bd4
#define RestartControlAnimation target_0200f274
#define CopyRuleEntries target_0202f5a8
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
typedef int s32;
#define M2C_FIELD(ptr, t, k) (*(t)((u8 *)(ptr) + (k)))
extern "C" {
extern int target_021cad24, gMessageBank;
extern MemberCallbackRecord target_0220b5e0[];
void ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int), RestartControlAnimation(u8 *, int),
    SetPromptTextImmediate(u8 *, int), MoveSpriteToObjectPos(u8 *, void *, int, int),
    SetEntryAnimation(u8 *, int, int), CopyRuleEntries(u8 *, u8 *, int),
    PositionEditorPanel_02204278(u8 *, MemberCallbackRecord);
int GetMessageString(void *, int);
}
struct EditorCells {
  u8 data[6];
};

extern "C" void CopyEditorRecordSlot(u8 *editor,
                                                        u8 *control) {

  s32 mode;
  u8 *object;

  s32 slotIndex;
  u8 *model;

  model = M2C_FIELD(&target_021cad24, u8 **, 0xb2c) + 0xBB89;
  ActivateButtonAndPlaySound(editor, control, 0U, 1, 0);
  M2C_FIELD(editor, u8 *, 0x58) = (u8)(M2C_FIELD(editor, u8 *, 0x58) | 0x80);
  RestartControlAnimation(editor + 0x38, 0xCU);
  {
    MemberCallbackRecord c = target_0220b5e0[234];
    c.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0xec) = c;
  }
  mode = M2C_FIELD(editor, s32 *, 0x2b730);
  switch (mode) {
  case 0x1:
    SetPromptTextImmediate(editor, (s32)GetMessageString(
                                &gMessageBank,
                                M2C_FIELD(editor, s32 *, 0x2B76C) + 0x150004));
    MoveSpriteToObjectPos(editor + 0x15158,
                    (void *)(((M2C_FIELD(editor, s32 *, 0x2B76C) + 1) * 0x170) +
                             (s32)(editor + 0x148B8)),
                    0xCU, 4);
    SetEntryAnimation(editor + 0x15158, 0, 3);
    slotIndex = M2C_FIELD(editor, s32 *, 0x2B76C) + 1;
    M2C_FIELD(editor, s32 *, 0x2B76C) = slotIndex;
    object = (M2C_FIELD(editor, s32 *, 0x2B768) * 0x2D0) + model;
    CopyRuleEntries((u8 *)((slotIndex * 0x78) + object),
                    (u8 *)(((slotIndex - 1) * 0x78) + object), 120);
    {
      MemberCallbackRecord c = target_0220b5e0[240];
      c.encodedThisAdjustment -= 112;
      PositionEditorPanel_02204278(editor, c);
    }
    return;
  case 0x40:
    SetPromptTextImmediate(editor, (s32)GetMessageString(
                                &gMessageBank,
                                M2C_FIELD(editor, s32 *, 0x2B76C) + 0x150021));
    MoveSpriteToObjectPos(editor + 0x15158,
                    (void *)(((M2C_FIELD(editor, s32 *, 0x2B76C) + 1) * 0x170) +
                             (s32)(editor + 0x148B8)),
                    0xCU, 4);
    SetEntryAnimation(editor + 0x15158, 0, 3);
    {
      int idx = ++M2C_FIELD(editor, s32 *, 0x2b76c);
      *(EditorCells *)(model + idx * 6 + 0x2a30) =
          *(EditorCells *)(model + (idx - 1) * 6 + 0x2a30);
    }
    {
      MemberCallbackRecord c = target_0220b5e0[110];
      c.encodedThisAdjustment -= 112;
      PositionEditorPanel_02204278(editor, c);
    }
    return;
  }
}
