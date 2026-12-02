#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021cad24[];
extern MemberCallbackRecord target_021e3040[];
void target_0203b55c(u8 *, u8 *, int), target_021e0d18(u8 *),
    target_0200f274(u8 *, int), target_0200ee2c(u8 *, int),
    target_02005ba4(u8 *, int);
}

extern "C" void ov015_021e04d8_usa_CommitEditedSceneText(u8 *s) {
  u8 text[25];
  target_0203b55c(s + 91220, text, 0);
  u8 *data = *(u8 **)(target_021cad24 + 0xb2c);
  data[0x34] = 0;
  target_0203b55c(s + 91220, data + 0x1c, 0);
  target_021e0d18(s);
  target_0200f274(s + 91220, 8);
  MemberCallbackRecord cb = target_021e3040[21];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 91400) = cb;
  target_0200ee2c(s + 135668, 0);
  target_0200ee2c(s + 136036, 0);
  s[0xcb0] &= ~1;
  target_02005ba4(s + 0x125ac, 8);
}
