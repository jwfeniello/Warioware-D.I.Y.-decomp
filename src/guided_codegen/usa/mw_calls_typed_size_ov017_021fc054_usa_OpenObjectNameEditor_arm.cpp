#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern int target_021a2c68, target_021a2c64, target_021a2ba0;
extern u8 target_021cad24[];
extern MemberCallbackRecord target_02205524[];
u8 *target_02031018(u8 *, int, int);
void target_0203b330(u8 *), target_021fb984(u8 *, int), target_0200e4a4(u8 *),
    target_0200ee2c(u8 *, int), target_0200e47c(u8 *),
    target_0203b390(u8 *, u8 *), target_021fd698(u8 *, int);
}

extern "C" void ov017_021fc054_usa_OpenObjectNameEditor(u8 *s) {
  s[0x58] &= ~128;
  target_0203b330(s + 0xfbd8);
  if (target_021a2c68 == 1) {
    target_021fb984(s + 0xfbd8, 2);
    target_0200e4a4(s + 0x1a808);
    target_0200ee2c(s + 0x1a808, 1);
    target_0200e4a4(s + 0x1a978);
    target_0200ee2c(s + 0x1a978, 1);
  } else {
    target_021fb984(s + 0xfbd8, 4);
    target_0200e47c(s + 0x1a978);
  }
  target_0203b390(s + 0xfbd8,
                  target_02031018(*(u8 **)(target_021cad24 + 0xb2c),
                                  target_021a2c64, target_021a2ba0));
  *(int *)(s + 0xfbe4) = 0;
  MemberCallbackRecord cb0 = target_02205524[37];
  cb0.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 111112) = cb0;
  MemberCallbackRecord cb1 = target_02205524[36];
  cb1.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 111120) = cb1;
  target_021fd698(s, 0);
}
