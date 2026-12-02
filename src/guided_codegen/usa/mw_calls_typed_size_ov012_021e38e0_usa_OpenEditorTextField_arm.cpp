#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern int target_021a2ca8;
extern u8 target_021cad24[];
extern MemberCallbackRecord target_021ecd00[];
int target_0203187c(u8 *, u8 *, int);
u8 *target_02030f94(u8 *, int), *target_020315e4(u8 *);
void target_0203b55c(u8 *, u8 *, int), target_021e74ec(u8 *),
    target_02037518(u8 *), target_021e7594(u8 *), target_0200f274(u8 *, int),
    target_0200ee2c(u8 *, int), target_02005ba4(u8 *, int),
    target_0203b330(u8 *);
}
extern "C" {
void target_0203ac8c(u8 *, int, int, int, int), target_0203cd4c(u8 *, int),
    target_0203b350(u8 *, u8 *), target_02038ca0(u8 *, u8 *, int),
    target_0200ea20(u8 *, int), target_0203a4c8(), target_0200e4a4(u8 *),
    target_021e7ae0(u8 *);
}

extern "C" void ov012_021e38e0_usa_OpenEditorTextField(u8 *s) {
  s[0x58] &= ~128;
  target_0203b330(s + 0x1e854);
  switch (*(short *)(s + 0x296a)) {
  case 0: {
    s[0x29e80] = 1;
    target_0203ac8c(s + 0x1e854, 880, 9, 104, 52);
    s[0x29e7a] = 0;
    target_0203cd4c(s + 0x1e854, 0);
    target_0203b350(s + 0x1e854,
                    target_02030f94((*(u8 **)(target_021cad24 + 0xb2c)),
                                    target_021a2ca8 - 1));
    target_02038ca0(s, s + 0x2578, target_0200c3cc(target_021a2760, 655387));
    break;
  }
  case 2: {
    s[0x29e80] = 0;
    target_0203ac8c(s + 0x1e854, 880, 12, 104, 52);
    s[0x29e7a] = 1;
    target_0203cd4c(s + 0x1e854, 0);
    target_0203b350(s + 0x1e854,
                    target_020315e4((*(u8 **)(target_021cad24 + 0xb2c))));
    target_02038ca0(s, s + 0x2578, target_0200c3cc(target_021a2760, 655388));
    break;
  }
  case 3: {
    s[0x29e80] = 0;
    target_0203ac8c(s + 0x1e854, 880, 12, 104, 52);
    s[0x29e7a] = 0;
    target_0203cd4c(s + 0x1e854, 1);
    u8 *data = (*(u8 **)(target_021cad24 + 0xb2c));
    data[0x34] = 0;
    target_0203b350(s + 0x1e854, data + 0x1c);
    target_02038ca0(s, s + 0x2578, target_0200c3cc(target_021a2760, 655386));
    break;
  }
  }
  target_0200ea20(s + 0x1e854, 1);
  MemberCallbackRecord cb0 = target_021ecd00[60];
  cb0.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 171652) = cb0;
  MemberCallbackRecord cb1 = target_021ecd00[59];
  cb1.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 171660) = cb1;
  MemberCallbackRecord cb2 = target_021ecd00[58];
  cb2.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 171668) = cb2;
  *(void (**)())(s + 0x29e9c) = target_0203a4c8;
  target_0200e4a4(s + 169092);
  target_0200e4a4(s + 169460);
  target_0200e4a4(s + 169828);
  target_0200ee2c(s + 169092, 1);
  target_0200ee2c(s + 169460, 1);
  target_0200ee2c(s + 169828, 1);
  target_021e7ae0(s);
  target_0200ea20(s + 10388, 0);
  target_0200ea20(s + 39292, 0);
  target_0200ea20(s + 96412, 0);
  target_0200ea20(s + 97732, 0);
  target_0200ea20(s + 99052, 0);
  target_0200ea20(s + 12108, 0);
  target_0200ea20(s + 13796, 0);
  target_0200ea20(s + 14748, 0);
  target_0200ea20(s + 15700, 0);
  s[0x2f6c] |= 128;
}
