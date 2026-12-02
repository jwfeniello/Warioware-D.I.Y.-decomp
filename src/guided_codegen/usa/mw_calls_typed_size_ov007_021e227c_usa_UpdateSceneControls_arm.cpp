#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_020c97d8[];
extern u8 target_021e5260[];
u8 *target_020059b4(u8 *);
void target_02005ba4(u8 *, int);
void target_021e2bb4(u8 *);
}
extern "C" void ov007_021e227c_usa_UpdateSceneControls(u8 *editor,
                                                       u8 *control) {
  target_02037bd4(editor, control, 0, 1, 0);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021e5260 + 0x148);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(control + 0x74) = callback;
  }
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021e5260 + 0x38);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(control + 0x5c) = callback;
  }
  u8 *result96 = target_020059b4(target_020c97d8);
  *(int *)(editor + 0x11f54) = *(unsigned short *)(result96);
  u8 *result116 = target_020059b4(target_020c97d8);
  *(int *)(editor + 0x11f58) = *(unsigned short *)(result116 + 0x2);
  *(int *)(editor + 0x11f60) = *(short *)(control + 0x14);
  *(u8 *)(editor + 0x11f64) = 1;
  *(int *)(editor + 0x11f30) = 0;
  target_021e2bb4(editor);
  target_02005ba4(editor + 0xf350, 56);
  *(int *)(editor + 0x1904c) = -1;
}
