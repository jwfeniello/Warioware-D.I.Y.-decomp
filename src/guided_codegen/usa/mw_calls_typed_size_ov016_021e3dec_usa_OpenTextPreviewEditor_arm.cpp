#include "src/guided_codegen/usa/prompt_positions.h"
struct Flags {
  unsigned char active : 1;
};
extern "C" {
extern u8 target_021e6108[], target_020c94f4[], target_021e419c[],
    target_021a0ad0[];
extern MemberCallbackRecord target_021e53f0[];
void target_0200136c(u8 *), target_02009380(u8 *, u8 *, int, int),
    target_021e2e78(u8 *), target_02038bbc(u8 *, u8 *, int),
    target_0200e4a4(u8 *), target_02038c68(u8 *), target_0200ea20(u8 *, int),
    target_0203b330(u8 *), target_0203b350(u8 *, u8 *),
    target_020416b0(u8 *, u8 *, int), target_0204128c(u8 *, u8 *),
    target_020423f4(u8 *), target_02042694(u8 *);
}

extern "C" void ov016_021e3dec_usa_OpenTextPreviewEditor(u8 *s) {
  u8 *volatile *asset = (u8 *volatile *)(target_021e419c + 0x7c);
  target_0200136c(target_021e6108);
  *(volatile unsigned *)(target_020c94f4 + 312) =
      (*(volatile unsigned *)(target_020c94f4 + 312) & ~8) | 1;
  *(volatile unsigned *)(target_020c94f4 + 16) =
      (*(volatile unsigned *)(target_020c94f4 + 16) & ~8) | 4;
  target_02009380(target_021a0ad0, *asset, 0, 0);
  target_021e2e78(s);
  target_02038bbc(s, s + 0x24e8, target_0200c3cc(target_021a2760, 0x90004));
  target_0200e4a4(s + 0xc84);
  ((Flags *)(s + 0xcb0))->active = 1;
  target_02038c68(s);
  MemberCallbackRecord cb0 = target_021e53f0[42];
  cb0.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 97572) = cb0;
  MemberCallbackRecord cb1 = target_021e53f0[57];
  cb1.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 97580) = cb1;
  MemberCallbackRecord cb2 = target_021e53f0[56];
  cb2.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 97588) = cb2;
  target_0200ea20(s + 0xc6f4, 1);
  target_0203b330(s + 0xc6f4);
  u8 *data = *(u8 **)(s + 0xc6bc);
  if (data) {
    data[0xa3] = 0;
    target_0203b350(s + 0xc6f4, data + 0x5b);
  }
  target_0200ea20(s + 0x94d8, 1);
  data = *(u8 **)(s + 0xc6bc);
  data[0xa3] = 0;
  target_020416b0(s + 0x94d8, data + 0x5b, 1);
  target_0204128c(s + 0x94d8, *(u8 **)(s + 0xc6bc));
  target_020423f4(s + 0x94d8);
  target_02042694(s + 0x94d8);
}
