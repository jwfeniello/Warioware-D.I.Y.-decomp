#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;

extern "C" {
extern int target_020c94f4[], target_021a2bdc, target_021a2be0;
extern MemberCallbackRecord target_021ef7c0[];
void target_0200d814(u8 *), target_0200d75c(u8 *, int, int, int, int, int),
    target_01ff87cc(u8 *, int, int), target_021e7200(u8 *, int, int);
}

extern "C" void ov002_021e59cc_usa_AnimateMenuSlotTransition(u8 *scene,
                                                             int selected) {
  target_020c94f4[131] = 0;
  target_020c94f4[133] = 255;
  target_020c94f4[122] = 0;
  target_020c94f4[143] = 0;
  u8 *anim = scene + 0x18084;
  short initial = *(short *)(anim + 20);
  target_0200d814(anim);
  target_0200d75c(anim, 0, -1, initial, 0, 1);
  target_0200d75c(anim, 8, -1, -255, 0, 0);
  MemberCallbackRecord base, first, second, dest;
  base = target_021ef7c0[73];
  base.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(scene + 0x180bc) = base;
  if (selected) {
    first = target_021ef7c0[72];
    first.encodedThisAdjustment -= 112;
    dest = first;
  } else {
    second = target_021ef7c0[71];
    second.encodedThisAdjustment -= 112;
    dest = second;
  }
  *(MemberCallbackRecord *)(scene + 0x18114) = dest;
  if (!selected) {
    target_01ff87cc(scene + 0x2660, 37, 0);
    target_021e7200(scene, target_021a2bdc, target_021a2be0);
  }
}
