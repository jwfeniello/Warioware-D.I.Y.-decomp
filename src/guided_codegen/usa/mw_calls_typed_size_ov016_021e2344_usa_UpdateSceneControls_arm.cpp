#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_020c94f4[];
extern u8 target_021a0a6c[];
extern u8 target_021a0ad0[];
extern u8 target_021e53f0[];
int target_02007eb0(int);
void target_02009b8c(u8 *);
void target_0200ea20(u8 *, int);
void target_02012198(u8 *, int, int, int, int);
void target_021e2e78(u8 *);
}
extern "C" void ov016_021e2344_usa_UpdateSceneControls(u8 *editor) {
  int result16 = target_02007eb0(36);
  *(short *)((*(int *)(((result16 * 12 + target_021a0a6c) + 4)) + 0)) = 0;
  int result48 = target_02007eb0(20);
  *(short *)((*(int *)(((result48 * 12 + target_021a0a6c) + 4)) + 0)) = 0;
  target_02009b8c(target_021a0ad0);
  *(int *)(target_020c94f4 + 0x138) = 16;
  *(int *)(target_020c94f4 + 0x10) = 18;
  target_021e2e78(editor);
  target_0200ea20(editor + 0x7280, 0);
  target_0200ea20(editor + 0x8ca0, 0);
  target_02012198(editor + 0xc2d4, 1, 16, 1, 1);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021e53f0 + 0xf0);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0xc388) = callback;
  }
}
