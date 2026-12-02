#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_0219f010[], target_021a4d24[], target_021cad24[],
    target_021a2d24[];
extern MemberCallbackRecord target_021e3040[];
int target_021e13b8(u8 *), target_021e20ac(u8 *);
void target_0202876c(u8 *), target_020386ec(u8 *, u8 *, MemberCallbackRecord),
    target_0200aa2c(u8 *, int), target_0203a2dc(u8 *, int),
    target_02005ba4(u8 *, int);
}

extern "C" void ov015_021e0938_usa_OpenSceneActionPrompt(u8 *s) {
  int msg = target_0200c3cc(target_021a2760, target_021e13b8(s));
  target_020388fc(s, s + 75080, msg, 512, 1, 11, 12, 20);
  target_020386ec(s, s + 89820, target_020bfc00);
  target_021a4d24[0xd72] = *(int *)(target_021cad24 + 0xb48);
  target_0200aa2c(s + 90020, 34);
  MemberCallbackRecord cb = target_021e3040[16];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 90000) = cb;
  target_0203a2dc(s + 89820, 4);
  target_02005ba4(s + 75180, 88);
  target_0219f010[0xd3] = 1;
}
