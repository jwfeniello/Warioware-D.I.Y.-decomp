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

extern "C" void ov006_021dff2c_usa_OpenProfileEntryScreen(u8 *s) {
  target_0200136c(target_021e2064);
  target_0200620c(target_020ca010, 50, 1);
  target_020c94f4.secondary |= 7;
  target_020c94f4.primary |= 9;
  target_02009380(target_021a0b20, target_021e212c, 0, 0);
  target_02009380(target_021a0b34, target_021e217c, 0, 0);
  target_02009380(target_021a0ad0, target_021e2158, 0, 0);
  target_02009380(target_021a0b0c, target_021e218c, 0, 0);
  target_021e0dd8(s);
  target_0200ea20(s + 19640, 1);
  target_0200ea20(s + 20592, 1);
  target_0200aa2c(s + 0x5138, 36);
  target_0200ea20(s + 17952, 1);
  target_0200ea20(s + 18168, 0);
  target_0200ea20(s + 18536, 0);
  target_0200ea20(s + 18904, 1);
  {
    MemberCallbackRecord cb = target_021e17a0[33];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 19012) = cb;
  }
  target_0200ea20(s + 19272, 0);
  target_0200ea20(s + 16048, 1);
  {
    MemberCallbackRecord cb = target_021e17a0[13];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 148) = cb;
  }
  target_02043ae4(s + 0x23e8, target_0200c3cc(target_021a2760, 0x180007));
  target_020183a4(s + 0x10b88);
  for (int i = 0; i < 8; i++)
    ((int *)(s + 0x11bc0))[i] = 0;
  target_02012198(s + 0x5438, 1, 16, 1, 1);
  *(MemberCallbackRecord *)(s + 0x54ec) = target_020bfc00;
  target_02037bd4(s, s + 0x3f88, 0, 0, 0);
}
