#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_02202600[];
extern u8 target_021a0af8[];
void target_0200ea20(u8 *, int), target_02011960(u8 *, int, int),
    target_0200ef44(u8 *, int, int), target_02008e20(u8 *, int),
    target_02038ca0(u8 *, u8 *, int), target_021f45f0(u8 *),
    target_021f489c(u8 *, int);
}

extern "C" void ov017_021ebca4_usa_OpenEditorGridPanel(u8 *s) {
  target_0200ea20(s + 11148, 0);
  target_0200ea20(s + 15100, 0);
  target_0200ea20(s + 18680, 0);
  target_0200ea20(s + 20772, 0);
  target_0200ea20(s + 22864, 0);
  target_0200ea20(s + 23840, 0);
  target_0200ea20(s + 25932, 0);
  target_0200ea20(s + 31372, 0);
  target_0200ea20(s + 31740, 0);
  target_0200ea20(s + 36064, 0);
  target_0200ea20(s + 36432, 0);
  target_0200ea20(s + 48424, 0);
  target_0200ea20(s + 115584, 0);
  target_0200ea20(s + 115952, 0);
  target_0200ea20(s + 61216, 0);
  target_0200ea20(s + 55480, 0);
  target_0200ea20(s + 55848, 0);
  target_0200ea20(s + 56216, 0);
  target_0200ea20(s + 56584, 0);
  target_0200ea20(s + 56952, 0);
  target_0200ea20(s + 57320, 0);
  target_0200ea20(s + 57688, 0);
  target_0200ea20(s + 0x14a18, 1);
  target_0200ea20(s + 0x18020, 1);
  for (int i = 0; i <= 32; i++)
    target_0200ea20(s + 0x14af0 + i * 0x170, 1);
  MemberCallbackRecord cb0 = target_02202600[86];
  cb0.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 96972) = cb0;
  MemberCallbackRecord cb1 = target_02202600[39];
  cb1.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 97340) = cb1;
  target_02011960(s + 0x17a60, 0, 0);
  target_0200ea20(s + 0x17a60, 1);
  target_0200ea20(s + 0x178f0, 1);
  target_0200ea20(s + 0x19cc8, 1);
  target_02011960(s + 0x17bd0, 0, 0);
  target_0200ef44(s + 0x18020, 0, 0);
  target_0200ef44(s + 0x19cc8, -22, -192);
  target_02008e20(target_021a0af8, 0);
  target_0200ea20(s + 0xc84, 1);
  target_02038ca0(s, s + 0x25c4, target_0200c3cc(target_021a2760, 0xe001b));
  target_021f45f0(s);
  target_021f489c(s, 0);
  s[0x58] &= ~128;
}
