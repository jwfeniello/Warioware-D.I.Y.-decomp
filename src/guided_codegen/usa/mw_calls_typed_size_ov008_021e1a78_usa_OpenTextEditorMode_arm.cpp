#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern int target_021a2c34;
extern u8 target_021cad24[];
extern MemberCallbackRecord target_021e5540[];
void target_021e2ea0(u8 *), target_0200ea20(u8 *, int), target_0200e4a4(u8 *),
    target_0200ee2c(u8 *, int), target_0203b330(u8 *),
    target_0203b2b8(u8 *, int), target_0203b390(u8 *, u8 *),
    target_0203cd4c(u8 *, int), target_0203a4c8(), target_0203a588(),
    target_0203a648(), target_02038ca0(u8 *, u8 *, int);
}

extern "C" void ov008_021e1a78_usa_OpenTextEditorMode(u8 *s) {
  s[0x58] &= ~128;
  target_021e2ea0(s);
  target_0200ea20(s + 152228, 0);
  target_0200ea20(s + 153916, 0);
  target_0200ea20(s + 160756, 0);
  target_0200ea20(s + 173484, 0);
  target_0200e4a4(s + 145756);
  target_0200e4a4(s + 146124);
  target_0200ea20(s + 146492, 0);
  target_0200ea20(s + 146860, 0);
  *(MemberCallbackRecord *)(s + 154096) = target_020bfc00;
  *(MemberCallbackRecord *)(s + 154008) = target_020bfc00;
  target_0203b330(s + 0x2fb50);
  target_0203b2b8(s + 0x2fb50, 0);
  u8 *data = *(u8 **)(target_021cad24 + 0xb2c);
  data[0x34] = 0;
  target_0203b390(s + 0x2fb50, data + 0x1c);
  target_0203cd4c(s + 0x2fb50, 1);
  target_0200ea20(s + 0x2fb50, 1);
  MemberCallbackRecord cb0 = target_021e5540[29];
  cb0.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 242048) = cb0;
  MemberCallbackRecord cb1 = target_021e5540[28];
  cb1.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 242056) = cb1;
  target_0200e4a4(s + 239488);
  target_0200ee2c(s + 239488, 1);
  target_0200e4a4(s + 239856);
  target_0200ee2c(s + 239856, 1);
  target_0200e4a4(s + 240224);
  target_0200ee2c(s + 240224, 1);
  switch (target_021a2c34) {
  case 0:
    *(void (**)())(s + 0x3b198) = target_0203a4c8;
    break;
  case 1:
    *(void (**)())(s + 0x3b198) = target_0203a588;
    break;
  case 2:
    *(void (**)())(s + 0x3b198) = target_0203a648;
    break;
  }
  target_02038ca0(s, s + 0x22528,
                  target_0200c3cc(target_021a2760, target_021a2c34 + 0x3000e));
}
