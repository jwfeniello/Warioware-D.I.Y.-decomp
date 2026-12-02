#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_0219f010[], target_021a4d24[], target_021cad24[],
    target_021a2d24[];
extern MemberCallbackRecord target_021e17a0[];
int target_021e13b8(u8 *), target_021e20ac(u8 *);
void target_0202876c(u8 *), target_020386ec(u8 *, u8 *, MemberCallbackRecord),
    target_0200aa2c(u8 *, int), target_0203a2dc(u8 *, int),
    target_02005ba4(u8 *, int);
}

extern "C" void ov006_021e0b70_usa_OpenSceneActionPrompt(u8 *s) {
  int msg = target_0200c3cc(target_021a2760, 0x18000e);
  target_020388fc(s, s + 9492, msg, 768, 1, 11, 12, 20);
  target_020386ec(s, s + 21160, target_020bfc00);
  target_0202876c(target_021a2d24);
  target_0200aa2c(s + 21360, 68);
  target_0203a2dc(s + 21160, 1);
  MemberCallbackRecord cb = target_021e17a0[25];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 21340) = cb;
  target_02005ba4(s + 288, 88);
  target_0219f010[0xd3] = 1;
}
