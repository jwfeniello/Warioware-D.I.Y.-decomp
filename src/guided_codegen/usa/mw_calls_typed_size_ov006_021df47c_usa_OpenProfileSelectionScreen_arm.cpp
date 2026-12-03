#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern u8 target_021e2064[], target_020ca010[], target_021a0b20[],
    target_021a0ad0[], target_021a0b34[], target_021a0b0c[], target_021e212c[],
    target_021e20bc[], target_021e217c[], target_021e2158[], target_021e218c[],
    target_021a2760[];
extern MemberCallbackRecord target_021e17a0[], target_020bfc00;
void target_0200136c(u8 *), target_0200620c(u8 *, int, int),
    target_02009380(u8 *, u8 *, int, int), target_021e0dd8(u8 *),
    target_0200ea20(u8 *, int), target_021e0e64(u8 *, int),
    target_0200e360(u8 *), target_0200f53c(u8 *, int),
    target_021e044c(u8 *, u8 *), target_02012198(u8 *, int, int, int, int),
    target_0200aa2c(u8 *, int), target_02043ae4(u8 *, u8 *),
    target_020183a4(u8 *), target_02037bd4(u8 *, u8 *, int, int, int);
u8 *target_0200c3cc(u8 *, int);
}
struct Display {
  u8 p[16];
  unsigned primary;
  u8 skip[0x124];
  unsigned secondary;
};
extern "C" Display target_020c94f4;

extern "C" void ov006_021df47c_usa_OpenProfileSelectionScreen(u8 *s,
                                                              u8 *control) {
  target_0200136c(target_021e2064);
  target_0200620c(target_020ca010, 127, 1);
  volatile Display *d = &target_020c94f4;
  volatile Display *d2 = &target_020c94f4;
  unsigned flags = d->secondary;
  flags &= ~2;
  flags |= 5;
  d->secondary = flags;
  unsigned bits = d2->primary;
  d2->primary = bits & ~12;
  target_02009380(target_021a0b20, target_021e212c, 0, 0);
  target_02009380(target_021a0ad0, target_021e20bc, 0, 0);
  target_021e0dd8(s);
  target_0200ea20(s + 19640, 1);
  target_0200ea20(s + 20592, 0);
  target_0200ea20(s + 9512, 1);
  target_0200ea20(s + 17952, 1);
  target_0200ea20(s + 18168, 1);
  {
    MemberCallbackRecord cb = target_021e17a0[32];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 18276) = cb;
  }
  target_0200ea20(s + 18536, 0);
  target_0200ea20(s + 18904, 0);
  target_0200ea20(s + 19272, 1);
  {
    MemberCallbackRecord cb = target_021e17a0[2];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 19380) = cb;
  }
  target_021e0e64(s, *(int *)(s + 0x11be4));
  target_0200e360(s + 0x2ea0);
  target_0200f53c(s + 0x4b48, 32);
  target_0200e360(s + 0x4b48);
  target_021e044c(s, control);
  target_02012198(s + 0x5438, 1, 16, 1, 1);
  *(MemberCallbackRecord *)(s + 0x54ec) = target_020bfc00;
}
