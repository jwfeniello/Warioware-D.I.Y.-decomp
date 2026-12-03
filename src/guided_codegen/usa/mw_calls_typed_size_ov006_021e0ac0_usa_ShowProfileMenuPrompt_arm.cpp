#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021e17a0[];
extern u8 target_020ca010[], target_021a2d5f[], target_021a2d4c[],
    target_021a4d24[];
void target_02012198(u8 *, int, int, int, int), target_020060b8(u8 *, int),
    target_020183dc(u8 *), target_02017b9c(u8 *);
}
extern "C" {
extern u8 target_021a2d24[], target_021cad24[];
extern int target_021a5850;
void target_0202c25c(u8 *), target_021e0b70(u8 *, u8 *),
    target_02011960(u8 *, int, int), target_02043ae4(u8 *, int),
    target_0200ea20(u8 *, int), target_0200f144(u8 *, u8 *, int, int);
}

extern "C" void ov006_021e0ac0_usa_ShowProfileMenuPrompt(u8 *s, u8 *w) {
  if (s[0x11be1])
    target_021e0b70(s, w);
  else {
    int msg = target_0200c3cc(target_021a2760, 0x18000f);
    target_020388fc(s, s + 0x2514, msg, 768, 1, 11, 12, 20);
    MemberCallbackRecord cb = target_020bfc00;
    target_02038514(s, cb, target_020bfc00);
  }
}
