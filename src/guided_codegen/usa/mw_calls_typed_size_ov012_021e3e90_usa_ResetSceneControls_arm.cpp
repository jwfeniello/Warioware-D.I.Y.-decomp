#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021ecd00[];
void target_0200f274(u8 *, int), target_0200ee2c(u8 *, int),
    target_021e74ec(u8 *);
}

extern "C" void ov012_021e3e90_usa_ResetSceneControls(u8 *s) {
  target_0200f274(s + 0x1e854, 8);
  MemberCallbackRecord cb = *(MemberCallbackRecord *)(target_021ecd00 + 0x1a8);
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 0x1e908) = cb;
  target_0200ee2c(s + 0x29484, 0);
  target_0200ee2c(s + 0x29764, 0);
  s[0xcb0] &= ~1;
  if (*(short *)(s + 0x296a) == 2)
    target_021e74ec(s);
}
