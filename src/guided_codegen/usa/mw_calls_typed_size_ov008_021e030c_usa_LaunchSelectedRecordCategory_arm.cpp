#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern u8 target_021cad24[], target_020ca010[], target_021a33da[],
    target_0219f010[];
extern unsigned target_021a5850;
extern int target_021a2c34, target_021a2bb4;
extern short target_020c0b5c, target_021a2b78;
extern MemberCallbackRecord target_021e5540[];
void target_02037bd4(u8 *, u8 *, int, int, int), target_02005f8c(u8 *, int),
    target_02005bb0(u8 *, int), target_02005f30(u8 *, int),
    target_02005ba4(u8 *, int), target_0200f084(u8 *, int, int, int, int),
    target_02012198(u8 *, int, int, int, int);
}
struct Widget {
  u8 pad[44];
  u8 flag;
  u8 rest[323];
};

extern "C" void ov008_021e030c_usa_LaunchSelectedRecordCategory(u8 *s, u8 *b) {
  target_02037bd4(s, b, 0, 1, 0);
  if (target_021a33da[target_021a2c34]) {
    target_0200f084(s + 0x22744 + target_021a2c34 * 368, 128, -48, 16, 4);
    target_0200f084(s + 0x22b94, 128, -48, 16, 4);
    ((Widget *)(s + 0x22744))[target_021a2c34].flag &= ~1;
    s[0x22bc0] &= ~1;
    target_02012198(s + 0x2fa44, 2, 16, 8, 1);
    MemberCallbackRecord cb = target_021e5540[46];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0x2faf8) = cb;
    target_020c0b5c = 1;
    target_021a2b78 = 0;
    target_021a2bb4 = 0;
    target_02005f8c(target_020ca010, 16);
    target_02005bb0(s + 0x2265c, 16);
    *(int *)(target_0219f010 + 216) = 0;
    target_0219f010[211] = 0;
  }
}
