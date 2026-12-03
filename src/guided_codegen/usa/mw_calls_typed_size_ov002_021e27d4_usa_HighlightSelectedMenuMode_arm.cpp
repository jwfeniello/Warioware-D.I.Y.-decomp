#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_020bfc00, target_021ef7c0[];
extern int target_020c94f4[];
void target_0200ea20(u8 *, int), target_02046830(u8 *, int, int),
    target_0200ef78(u8 *, u8 *), target_020463c0(u8 *, int, int, int),
    target_021e26b0(u8 *, u8 *);
}

extern "C" void ov002_021e27d4_usa_HighlightSelectedMenuMode(u8 *scene,
                                                             u8 *widget) {
  *(MemberCallbackRecord *)(widget + 180) = target_020bfc00;
  scene[88] |= 128;
  switch (*(int *)(scene + 0x2dc4c)) {
  case 5: {
    target_0200ea20(scene + 0x21c9c, 1);
    target_02046830(scene + 0x21c9c, 16, 1);
    target_0200ef78(scene + 0x21c9c, scene + 0xb774);
    scene[0x21d66] = 1;
    *(short *)(scene + 0x21cb6) = 20;
    *(short *)(scene + 0x21cb8) = 20;
    *(short *)(scene + 0x21d68) = 20;
    scene[0x21d64] |= 4;
    target_020463c0(scene + 0x21c9c, 1, 16, -1);
    MemberCallbackRecord p = target_021ef7c0[128];
    p.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 0x21d50) = p;
    target_020c94f4[69] |= 1;
    break;
  }
  case 6: {
    target_0200ea20(scene + 0x21c9c, 1);
    target_02046830(scene + 0x21c9c, 16, 1);
    target_0200ef78(scene + 0x21c9c, scene + 0xb8e4);
    scene[0x21d66] = 1;
    *(short *)(scene + 0x21cb6) = 20;
    *(short *)(scene + 0x21cb8) = 20;
    *(short *)(scene + 0x21d68) = 20;
    scene[0x21d64] |= 4;
    target_020463c0(scene + 0x21c9c, 1, 16, -1);
    MemberCallbackRecord p = target_021ef7c0[2];
    p.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 0x21d50) = p;
    target_020c94f4[69] |= 1;
    break;
  }
  case 18:
    target_021e26b0(scene, widget);
    break;
  }
}
