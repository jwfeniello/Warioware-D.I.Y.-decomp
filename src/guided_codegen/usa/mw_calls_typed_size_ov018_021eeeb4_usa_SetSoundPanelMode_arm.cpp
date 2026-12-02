#include "src/guided_codegen/usa/ov018_sound_panel.h"
extern "C" {
extern u8 target_021a2760[];
int target_0200c3cc(u8 *, int);
void target_02037bd4(u8 *, u8 *, int, int, int), target_02039814(u8 *, int),
    target_021f66a4(u8 *, int);
void target_021f43fc(u8 *);
}
extern "C" void ov018_021eeeb4_usa_SetSoundPanelMode(u8 *editor, u8 *control) {
  target_02037bd4(editor, control, 1, 1, 0);
  target_02039814(editor, target_0200c3cc(target_021a2760, 1507332));
  MemberCallbackRecord p = {target_0220a244[75].functionAddress,
                            target_0220a244[75].encodedThisAdjustment - 112};
  *(MemberCallbackRecord *)(control + 0x6c) = p;
  target_021f66a4(editor, 0);
  editor[0xda40] |= 4;
  *(int *)(editor + 0xdb08) = 0;
  editor[0xdbb0] |= 4;
  *(int *)(editor + 0xdc78) = 0;
  target_021f43fc(editor);
  editor[0xa81e] = 1;
}
