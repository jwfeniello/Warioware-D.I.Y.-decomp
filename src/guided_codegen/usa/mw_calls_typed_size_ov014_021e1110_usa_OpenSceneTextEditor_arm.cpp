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

extern "C" void ov014_021e1110_usa_OpenSceneTextEditor(u8 *s) {
  target_021e180c(s);
  s[0x58] &= ~128;
  target_0200136c(target_021e395c);
  target_02009380(target_021a0ad0, target_021e3a14, 0, 0);
  target_0203b330(s + 0x7318);
  target_0203ac8c(s + 0x7318, 880, 12, 104, 52);
  target_0203cd4c(s + 0x7318, 1);
  *(void (**)())(s + 0x12960) = target_0203a648;
  target_021b5d24[0x34] = 0;
  target_0203b350(s + 0x7318, target_021b5d40);
  target_0200ea20(s + 0x7318, 1);
  MemberCallbackRecord cb0 = target_021e2c00[54];
  cb0.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 76104) = cb0;
  MemberCallbackRecord cb1 = target_021e2c00[23];
  cb1.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 76112) = cb1;
  target_0200e4a4(s + 73544);
  target_0200e4a4(s + 73912);
  target_0200e4a4(s + 74280);
  target_0200ee2c(s + 73544, 1);
  target_0200ee2c(s + 73912, 1);
  target_0200ee2c(s + 74280, 1);
}
