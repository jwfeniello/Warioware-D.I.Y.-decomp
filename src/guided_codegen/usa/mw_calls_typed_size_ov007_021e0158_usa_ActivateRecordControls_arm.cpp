#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021e5260[];
void target_0200aa2c(u8 *, int);
void target_02011960(u8 *, int, int);
void target_021e3f40(u8 *);
}

extern "C" void ov007_021e0158_usa_ActivateRecordControls(u8 *editor,
                                                          u8 *control) {
  target_02037bd4(editor, control, 0, 1, 0);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021e5260 + 0x120);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(control + 0x6c) = callback;
  }
  target_0200aa2c(editor + 0x3cf4, 94);
  target_02011960(editor + 0x85bc, 0, 1);
  target_02011960(editor + 0xb1f4, 0, 1);
  target_02011960(editor + 0xae3c, 0, 1);
  target_02011960(editor + 0xafac, 0, 1);
  *(u8 *)(editor + 0x11c3c) = 1;
  target_021e3f40(editor);
}
