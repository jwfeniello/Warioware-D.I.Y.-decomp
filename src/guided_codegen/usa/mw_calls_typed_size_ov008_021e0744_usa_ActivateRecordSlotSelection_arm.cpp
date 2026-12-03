#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern int target_021a2c34, target_021a2bec, target_021a2bf0;
extern u8 target_021a2d24[], target_021cad24[];
extern MemberCallbackRecord target_021e5540[];
void target_02037bd4(u8 *, u8 *, int, int, int),
    target_020955c4(u8 *, u8 *, unsigned), target_0202a3dc(u8 *, int, int, int),
    target_0200ee2c(u8 *, int), target_0200f274(u8 *, int),
    target_02005ba4(u8 *, int);
unsigned target_0202d410(int);
short target_0202a3f0(u8 *, int, int);
}
struct Widget {
  u8 data[368];
};
extern "C" {
extern u8 target_021e63a4[], target_021a0ad0[], target_021a0b20[],
    target_020c94f4[], *target_021e5700[], *target_021e56dc[];
extern MemberCallbackRecord target_020bfc00;
void target_0202be60(u8 *, u8 *, int, int, int), target_021e3578(u8 *),
    target_0200136c(u8 *), target_02009380(u8 *, u8 *, int, int),
    target_0200ea20(u8 *, int), target_02012198(u8 *, int, int, int, int),
    target_02005b84(u8 *, int), target_02005bb0(u8 *, int),
    target_0200ef78(u8 *, u8 *), target_0200d814(u8 *),
    target_0200e560(u8 *, int, int), target_0200d840(u8 *, int),
    target_0200aa2c(u8 *, short);
int target_02039df4();
}

extern "C" void ov008_021e0744_usa_ActivateRecordSlotSelection(u8 *s) {
  target_02012198(s + 0x2fa44, 2, 16, 1, 1);
  target_02005bb0(s + 0x22654, 100);
  target_0200f274(s + 56, 24);
  {
    MemberCallbackRecord cb = target_021e5540[24];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 236) = cb;
  }
  *(MemberCallbackRecord *)(s + 148) = target_020bfc00;
  target_021a2bec = 0;
  target_0200ef78(s + 0x24e54, s + 0x24b74);
  for (int i = 0; i < 2; i++) {
    u8 *w = ((Widget *)(s + 0x24b74))[i + 3].data;
    target_0200d814(w + 36);
    target_0200e560(w, 0, 0);
  }
  target_0200d840(((Widget *)(s + 0x24b74))[target_021a2bec + 3].data + 36, 3);
  switch (target_021a2c34) {
  case 0:
    target_021a2bf0 = target_021a2bec + 1;
    break;
  case 1:
    target_021a2bf0 = target_021a2bec + 3;
    break;
  case 2:
    target_021a2bf0 = target_021a2bec + 5;
    break;
  }
  target_0200aa2c(s + 0x24714, target_021a2bf0 + 81);
}
