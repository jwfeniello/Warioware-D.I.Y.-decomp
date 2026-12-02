#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021b5d24[], target_021b5d40[], target_021e395c[],
    target_021e3a14[], target_021a0ad0[];
extern MemberCallbackRecord target_021e2c00[];
void target_021e180c(u8 *), target_0200136c(u8 *),
    target_02009380(u8 *, u8 *, int, int), target_0203b330(u8 *),
    target_0203ac8c(u8 *, int, int, int, int), target_0203cd4c(u8 *, int),
    target_0203a648(), target_0203b350(u8 *, u8 *), target_0200ea20(u8 *, int),
    target_0200e4a4(u8 *), target_0200ee2c(u8 *, int),
    target_0203b55c(u8 *, u8 *, int), target_021e1dd8(u8 *),
    target_0200f274(u8 *, int);
}

extern "C" void ov014_021e12ec_usa_CommitEditedSceneText(u8 *s) {
  target_021b5d24[0x34] = 0;
  target_0203b55c(s + 0x7318, target_021b5d40, 0);
  target_021e1dd8(s);
  target_0200f274(s + 0x7318, 8);
  MemberCallbackRecord cb = target_021e2c00[21];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 0x73cc) = cb;
  target_0200ee2c(s + 0x120b8, 0);
  target_0200ee2c(s + 0x12228, 0);
  s[0xcb0] &= ~1;
}
