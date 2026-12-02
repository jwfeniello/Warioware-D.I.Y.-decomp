
#include "src/guided_codegen/usa/ov018_sound_panel.h"
extern "C" {
extern u8 target_021a2b75, target_021a2b6b;
extern int target_021a2be4;
void target_02037bd4(u8 *, u8 *, int, int, int),
    target_02012198(u8 *, int, int, int, int), target_021f4430(u8 *, int);
}
extern "C" void ov018_021efc64_usa_ChooseSoundPanelCallback(u8 *editor,
                                                            u8 *control) {
  target_02037bd4(editor, control, 0, 1, 0);
  target_02012198(editor + 0x1bc84, 2, 16, 1, 1);
  if (target_021a2b75) {
    target_02012198(editor + 0x1bc84, 2, 16, 1, 1);
    {
      MemberCallbackRecord p = {target_0220a244[15].functionAddress,
                                target_0220a244[15].encodedThisAdjustment -
                                    112};
      *(MemberCallbackRecord *)(editor + 0x1bd38) = p;
    }
    editor[0xa854] &= ~0x80;
    target_021f4430(editor, 16);
    target_021a2be4 = -1;
  } else if (editor[0x1c9e4]) {
    {
      MemberCallbackRecord p = {target_0220a244[50].functionAddress,
                                target_0220a244[50].encodedThisAdjustment -
                                    112};
      *(MemberCallbackRecord *)(editor + 0x1bd38) = p;
    }
  } else {
    {
      MemberCallbackRecord p = {target_0220a244[62].functionAddress,
                                target_0220a244[62].encodedThisAdjustment -
                                    112};
      *(MemberCallbackRecord *)(editor + 0x1bd38) = p;
    }
    target_021a2b6b = 1;
  }
}
