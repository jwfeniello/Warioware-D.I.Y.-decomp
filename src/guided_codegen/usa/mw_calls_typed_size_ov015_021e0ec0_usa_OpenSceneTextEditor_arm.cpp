#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021cad24[], target_021a0ad0[], target_021e3ac4[],
    target_021e3b90[];
extern MemberCallbackRecord target_021e3040[];
void target_0203a4c8(), target_0203b330(u8 *),
    target_0203ac8c(u8 *, int, int, int, int), target_0203cd4c(u8 *, int),
    target_0203b350(u8 *, u8 *), target_0200ea20(u8 *, int),
    target_0200e4a4(u8 *), target_0200ee2c(u8 *, int), target_0200136c(u8 *),
    target_02009380(u8 *, u8 *, int, int), target_02038ca0(u8 *, u8 *, int);
}

extern "C" void ov015_021e0ec0_usa_OpenSceneTextEditor(u8 *s) {
  s[0x58] &= ~128;
  target_0203b330(s + 91220);
  target_0203ac8c(s + 91220, 880, 12, 104, 52);
  target_0203cd4c(s + 91220, 1);
  *(void (**)())(s + 137884) = target_0203a4c8;
  u8 *data = *(u8 **)(target_021cad24 + 0xb2c);
  data[0x34] = 0;
  target_0203b350(s + 91220, data + 0x1c);
  target_0200ea20(s + 91220, 1);
  MemberCallbackRecord cb0 = target_021e3040[23];
  cb0.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 137860) = cb0;
  MemberCallbackRecord cb1 = target_021e3040[3];
  cb1.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 137868) = cb1;
  target_0200e4a4(s + 135300);
  target_0200e4a4(s + 135668);
  target_0200e4a4(s + 136036);
  target_0200ee2c(s + 135300, 1);
  target_0200ee2c(s + 135668, 1);
  target_0200ee2c(s + 136036, 1);
  target_0200136c(target_021e3ac4);
  target_02009380(target_021a0ad0, target_021e3b90, 0, 0);
  target_0200ea20(s + 75188, 0);
  target_0200ea20(s + 76164, 0);
  target_0200ea20(s + 87916, 0);
  target_0200ea20(s + 88868, 0);
  target_02038ca0(s, s + 74968, target_0200c3cc(target_021a2760, 3407877));
}
