#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021cad24[], target_021a0ad0[], target_021e4224[],
    target_021e42d8[];
extern MemberCallbackRecord target_021e3440[];
void target_0203a588(), target_0203b330(u8 *),
    target_0203ac8c(u8 *, int, int, int, int), target_0203cd4c(u8 *, int),
    target_0203b350(u8 *, u8 *), target_0200ea20(u8 *, int),
    target_0200e4a4(u8 *), target_0200ee2c(u8 *, int), target_0200136c(u8 *),
    target_02009380(u8 *, u8 *, int, int), target_02038ca0(u8 *, u8 *, int);
}

extern "C" void ov013_021e1af8_usa_OpenSceneTextEditor(u8 *s) {
  s[0x58] &= ~128;
  target_0203b330(s + 53208);
  target_0203ac8c(s + 53208, 880, 12, 104, 52);
  target_0203cd4c(s + 53208, 1);
  *(void (**)())(s + 99872) = target_0203a588;
  u8 *data = *(u8 **)(target_021cad24 + 0xb2c);
  data[0x34] = 0;
  target_0203b350(s + 53208, data + 0x1c);
  target_0200ea20(s + 53208, 1);
  MemberCallbackRecord cb0 = target_021e3440[2];
  cb0.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 99848) = cb0;
  MemberCallbackRecord cb1 = target_021e3440[18];
  cb1.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 99856) = cb1;
  target_0200e4a4(s + 97288);
  target_0200e4a4(s + 97656);
  target_0200e4a4(s + 98024);
  target_0200ee2c(s + 97288, 1);
  target_0200ee2c(s + 97656, 1);
  target_0200ee2c(s + 98024, 1);
  target_0200136c(target_021e4224);
  target_02009380(target_021a0ad0, target_021e42d8, 0, 0);
  target_0200ea20(s + 9608, 0);
  target_0200ea20(s + 10584, 0);
  target_0200ea20(s + 12272, 0);
  target_0200ea20(s + 22424, 0);
  target_0200ea20(s + 23376, 0);
  target_0200ea20(s + 23960, 0);
  target_0200ea20(s + 24912, 0);
  target_02038ca0(s, s + 9432, target_0200c3cc(target_021a2760, 786439));
}
