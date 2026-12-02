#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021a0ad0[];
extern MemberCallbackRecord target_021e2c00[];
void target_02008e20(u8 *, unsigned short);
void target_0200ea20(u8 *, int);
}
extern "C" void ov014_021e0da4_usa_UpdateSceneControls(u8 *editor) {
  *(u8 *)(editor + 0x58) = (*(u8 *)(editor + 0x58) & ~128);
  target_02008e20(target_021a0ad0, 0);
  target_0200ea20(editor + 0x4eac, 0);
  int result60 = target_0200c3cc(target_021a2760, 1703936);
  target_020388fc(editor, editor + 0x2604, result60, 640, 1, 11, 12, 20);
  MemberCallbackRecord callback0, callback1;
  callback1 = target_021e2c00[11];
  callback1.encodedThisAdjustment -= 112;
  callback0 = target_021e2c00[28];
  callback0.encodedThisAdjustment -= 112;
  target_02038290(editor, 0, callback0, callback1, target_020bfc00,
                  target_020bfc00, target_020bfc00);
}
