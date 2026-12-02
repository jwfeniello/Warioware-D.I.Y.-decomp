#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021ecd00[];
extern int target_021a2c24;
extern u8 target_0219f010[];
int target_021e9da8(u8 *);
void target_020386ec(u8 *, u8 *, MemberCallbackRecord),
    target_0200aa2c(u8 *, int), target_0203a2dc(u8 *, int),
    target_02005ba4(u8 *, int);
}

extern "C" void ov012_021e66c8_usa_OpenSceneModePrompt(u8 *s) {
  int msg = target_0200c3cc(target_021a2760, target_021e9da8(s));
  target_020388fc(s, s + 0x27e4, msg, 608, 1, 11, 12, 20);
  target_020386ec(s, s + 0x1dd24, target_020bfc00);
  target_0200aa2c(s + 0x1ddec, 41);
  MemberCallbackRecord cb = target_021ecd00[52];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 0x1ddd8) = cb;
  switch (target_021a2c24) {
  case 0:
  case 4:
    target_0203a2dc(s + 0x1dd24, 2);
    break;
  case 2:
    target_0203a2dc(s + 0x1dd24, 4);
    break;
  case 3:
    target_0203a2dc(s + 0x1dd24, 3);
    break;
  }
  target_02005ba4(s + 0x285c, 88);
  target_0219f010[0xd3] = 1;
}
