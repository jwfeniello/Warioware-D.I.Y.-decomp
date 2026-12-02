#include "src/guided_codegen/usa/ov018_sound_panel.h"
extern "C" {
extern u8 target_021a2760[];
int target_0200c3cc(u8 *, int);
void target_02037bd4(u8 *, u8 *, int, int, int), target_02039814(u8 *, int),
    target_02011960(u8 *, int, int), target_021f5fec(u8 *),
    target_021f6df4(u8 *, int, int), target_021f66a4(u8 *, int),
    target_0200aa2c(u8 *, int), target_021f43fc(u8 *);
}
extern "C" void ov018_021eed00_usa_InitializeSoundPanelMode(u8 *editor,
                                                            u8 *control) {
  target_02037bd4(editor, control, 0, 1, 0);
  target_02039814(editor, target_0200c3cc(target_021a2760, 0x170009));
  target_02011960(editor + 0xaa7c, 2, 0);
  {
    MemberCallbackRecord p = {target_0220a244[36].functionAddress,
                              target_0220a244[36].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(editor + 0xaae8) = p;
  }
  target_021f5fec(editor);
  target_021f6df4(editor, 0, 0);
  target_021f66a4(editor, 0);
  target_0200aa2c(editor + 0xdadc, 142);
  target_0200aa2c(editor + 0xdc4c, 145);
  editor[0xda40] |= 4;
  editor[0xdbb0] |= 4;
  target_021f43fc(editor);
  editor[0xa81e] = 1;
}
