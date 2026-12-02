#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_0219f010[];
extern u8 target_021cad24[];
extern u8 target_021e3440[];
void target_0200aa2c(u8 *, int);
void target_0200d814(u8 *);
}
extern "C" void target_021e1984(u8 *);

extern "C" void ov013_021e0828_usa_ResetSceneControls(u8 *editor, u8 *control) {
  target_02037bd4(editor, control, 1, 1, 0);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021e3440 + 0x118);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(control + 0x6c) = callback;
  }
  *(u8 *)(target_0219f010 + 0xd3) = 0;
  *(u8 *)(editor + 0x18628) = 0;
  target_0200d814(editor + 0x6d34);
  if (*(u8 *)((*(int *)(target_021cad24 + 0xb2c) + 256)) != 0) {
    target_0200aa2c(editor + 0x6dd8, 79);
  } else {
    target_0200aa2c(editor + 0x6dd8, 76);
  }
  target_021e1984(editor);
}
