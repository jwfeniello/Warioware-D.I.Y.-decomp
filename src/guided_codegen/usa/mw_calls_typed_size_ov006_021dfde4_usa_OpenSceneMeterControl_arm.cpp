#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021e17a0[];
extern u8 target_020ca010[], target_021a2d5f[], target_021a2d4c[],
    target_021a4d24[];
void target_02012198(u8 *, int, int, int, int), target_020060b8(u8 *, int),
    target_020183dc(u8 *), target_02017b9c(u8 *);
}

extern "C" void ov006_021dfde4_usa_OpenSceneMeterControl(u8 *s, u8 *w) {
  target_02037bd4(s, w, 0, 1, 0);
  target_02012198(s + 0x5438, 2, 16, 8, 1);
  MemberCallbackRecord next = target_021e17a0[35];
  next.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 0x54ec) = next;
  int enabled = s[0x11be0] ? 1 : 0;
  *(int *)(s + 0x11be8) = enabled;
  target_020060b8(target_020ca010, enabled);
}
