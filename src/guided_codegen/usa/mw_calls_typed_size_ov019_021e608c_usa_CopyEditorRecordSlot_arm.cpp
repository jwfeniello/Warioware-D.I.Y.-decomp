#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
typedef int s32;
#define M2C_FIELD(ptr, t, k) (*(t)((u8 *)(ptr) + (k)))
extern "C" {
extern int target_021cad24, target_021a2760;
extern MemberCallbackRecord target_0220b5e0[];
void target_02037bd4(u8 *, u8 *, int, int, int), target_0200f274(u8 *, int),
    target_02039814(u8 *, int), target_0200f144(u8 *, void *, int, int),
    target_02011960(u8 *, int, int), target_0202f5a8(u8 *, u8 *, int),
    target_02204278(u8 *, MemberCallbackRecord);
int target_0200c3cc(void *, int);
}
struct EditorCells {
  u8 data[6];
};

extern "C" void ov019_021e608c_usa_CopyEditorRecordSlot(u8 *editor,
                                                        u8 *control) {

  s32 mode;
  u8 *object;

  s32 slotIndex;
  u8 *model;

  model = M2C_FIELD(&target_021cad24, u8 **, 0xb2c) + 0xBB89;
  target_02037bd4(editor, control, 0U, 1, 0);
  M2C_FIELD(editor, u8 *, 0x58) = (u8)(M2C_FIELD(editor, u8 *, 0x58) | 0x80);
  target_0200f274(editor + 0x38, 0xCU);
  {
    MemberCallbackRecord c = target_0220b5e0[234];
    c.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0xec) = c;
  }
  mode = M2C_FIELD(editor, s32 *, 0x2b730);
  switch (mode) {
  case 0x1:
    target_02039814(editor, (s32)target_0200c3cc(
                                &target_021a2760,
                                M2C_FIELD(editor, s32 *, 0x2B76C) + 0x150004));
    target_0200f144(editor + 0x15158,
                    (void *)(((M2C_FIELD(editor, s32 *, 0x2B76C) + 1) * 0x170) +
                             (s32)(editor + 0x148B8)),
                    0xCU, 4);
    target_02011960(editor + 0x15158, 0, 3);
    slotIndex = M2C_FIELD(editor, s32 *, 0x2B76C) + 1;
    M2C_FIELD(editor, s32 *, 0x2B76C) = slotIndex;
    object = (M2C_FIELD(editor, s32 *, 0x2B768) * 0x2D0) + model;
    target_0202f5a8((u8 *)((slotIndex * 0x78) + object),
                    (u8 *)(((slotIndex - 1) * 0x78) + object), 120);
    {
      MemberCallbackRecord c = target_0220b5e0[240];
      c.encodedThisAdjustment -= 112;
      target_02204278(editor, c);
    }
    return;
  case 0x40:
    target_02039814(editor, (s32)target_0200c3cc(
                                &target_021a2760,
                                M2C_FIELD(editor, s32 *, 0x2B76C) + 0x150021));
    target_0200f144(editor + 0x15158,
                    (void *)(((M2C_FIELD(editor, s32 *, 0x2B76C) + 1) * 0x170) +
                             (s32)(editor + 0x148B8)),
                    0xCU, 4);
    target_02011960(editor + 0x15158, 0, 3);
    {
      int idx = ++M2C_FIELD(editor, s32 *, 0x2b76c);
      *(EditorCells *)(model + idx * 6 + 0x2a30) =
          *(EditorCells *)(model + (idx - 1) * 6 + 0x2a30);
    }
    {
      MemberCallbackRecord c = target_0220b5e0[110];
      c.encodedThisAdjustment -= 112;
      target_02204278(editor, c);
    }
    return;
  }
}
