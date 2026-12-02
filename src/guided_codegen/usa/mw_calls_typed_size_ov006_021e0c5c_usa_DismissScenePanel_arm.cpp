#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern u8 target_0219f010[], target_021a2d24[], target_020ca010[];
extern MemberCallbackRecord target_021e17a0;
void target_020387d4(u8 *), target_0202b1b0(u8 *),
    target_02012198(u8 *, int, int, int, int), target_02005f8c(u8 *, int);
}

extern "C" void ov006_021e0c5c_usa_DismissScenePanel(u8 *s) {
  target_020387d4(s);
  target_0219f010[0xd3] = 0;
  target_0202b1b0(target_021a2d24);
  target_02012198(s + 0x5438, 2, 16, 1, 1);
  MemberCallbackRecord cb = target_021e17a0;
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 0x54ec) = cb;
  target_02005f8c(target_020ca010, 16);
}
