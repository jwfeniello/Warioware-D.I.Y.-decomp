
#include "src/guided_codegen/usa/ov018_sound_panel.h"
extern "C" {
extern u8 target_021a2760[], target_020c97d8[], *target_021a2c1c;
int target_021f79c0(u8 *, u8 *), target_0200c3cc(u8 *, int),
    target_0200eed4(u8 *), target_021f78a0(u8 *);
unsigned short *target_020059b4(u8 *);
void target_02011960(u8 *, int, int), target_02039814(u8 *, int),
    target_020956d8(u8 *, u8 *, int), target_02005ba4(u8 *, int);
}
extern "C" void ov018_021eef6c_usa_BeginSoundControlEdit(u8 *editor,
                                                         u8 *control) {
  if (!target_021f79c0(editor, control))
    return;
  {
    MemberCallbackRecord p = {target_0220a244[22].functionAddress,
                              target_0220a244[22].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(control + 0x74) = p;
  }
  {
    MemberCallbackRecord p = {target_0220a244[73].functionAddress,
                              target_0220a244[73].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(control + 0x5c) = p;
  }
  target_02011960(editor + 0xb6d4, 0, 1);
  target_02039814(editor, target_0200c3cc(target_021a2760, 0x17000a));
  *(int *)(editor + 0x1c5d4) = target_0200eed4(control);
  *(int *)(editor + 0x1c5d8) = *target_020059b4(target_020c97d8);
  *(int *)(editor + 0x1c5dc) = -1;
  editor[0x1c5e0] = 0;
  editor[0x20a48] = target_021f78a0(editor);
  editor[0x2244b] = 1;
  target_020956d8(target_021a2c1c, editor + 0x20a64, 0x19e7);
  target_02005ba4(editor + 0x25a0, 56);
}
