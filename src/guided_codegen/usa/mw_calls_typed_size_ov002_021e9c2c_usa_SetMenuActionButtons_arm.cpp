#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_021ef7c0[];
extern int target_021a2c60, target_021a2be0;
extern u8 target_021a2b67, target_021efff0[], target_021ed51c[],
    target_021ed55c[], target_021f0030[];
void target_021e9a6c(u8 *, u8 *, u8 *), target_0200f67c(u8 *, int),
    target_0200f5e0(u8 *, int), target_0200f610(u8 *, int),
    target_0200ea20(u8 *, int), target_0200ee2c(u8 *, int),
    target_021e9ab0(u8 *, u8 *, int, MemberCallbackRecord);
}

extern "C" void
ov002_021e9c2c_usa_SetMenuActionButtons(u8 *scene, int active, int mode,
                                        MemberCallbackRecord callback) {
  if (active) {
    switch (mode) {
    case 2:
      if (target_021a2c60 == 2 && !target_021a2b67) {
        target_021e9a6c(scene, scene + 67332, target_021efff0);
        {
          MemberCallbackRecord cb = target_021ef7c0[11];
          cb.encodedThisAdjustment -= 112;
          *(MemberCallbackRecord *)(scene + 67440) = cb;
        }
      } else {
        target_021e9a6c(scene, scene + 67332, target_021ed51c);
        {
          MemberCallbackRecord cb = target_021ef7c0[127];
          cb.encodedThisAdjustment -= 112;
          *(MemberCallbackRecord *)(scene + 67440) = cb;
        }
        target_0200f67c(scene + 0x10704, 58);
      }
      target_021e9a6c(scene, scene + 67700, target_021ed55c);
      {
        MemberCallbackRecord cb = target_021ef7c0[20];
        cb.encodedThisAdjustment -= 112;
        *(MemberCallbackRecord *)(scene + 67808) = cb;
      }
      target_0200f5e0(scene + 0x10874, 58);
      scene[0x10894] &= ~128;
      break;
    case 3: {
      MemberCallbackRecord cb = target_021ef7c0[43];
      cb.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(scene + 67440) = cb;
    }
      {
        MemberCallbackRecord cb = target_021ef7c0[113];
        cb.encodedThisAdjustment -= 112;
        *(MemberCallbackRecord *)(scene + 67808) = cb;
      }
      scene[0x10894] &= ~128;
      break;
    case 4:
      if (target_021a2c60 == 2) {
        target_021e9a6c(scene, scene + 67332, target_021ed51c);
        {
          MemberCallbackRecord cb = target_021ef7c0[10];
          cb.encodedThisAdjustment -= 112;
          *(MemberCallbackRecord *)(scene + 67440) = cb;
        }
        target_021e9a6c(scene, scene + 67700, target_021f0030);
        {
          MemberCallbackRecord cb = target_021ef7c0[146];
          cb.encodedThisAdjustment -= 112;
          *(MemberCallbackRecord *)(scene + 67808) = cb;
        }
        target_0200f610(scene + 0x10874, 32);
        scene[0x10894] |= 128;
      } else {
        target_021e9a6c(scene, scene + 67332, target_021efff0);
        {
          MemberCallbackRecord cb = target_021ef7c0[105];
          cb.encodedThisAdjustment -= 112;
          *(MemberCallbackRecord *)(scene + 67440) = cb;
        }
        target_021e9a6c(scene, scene + 67700, target_021f0030);
        {
          MemberCallbackRecord cb = target_021ef7c0[102];
          cb.encodedThisAdjustment -= 112;
          *(MemberCallbackRecord *)(scene + 67808) = cb;
        }
        target_0200f610(scene + 0x10874, 32);
        scene[0x10894] |= 128;
      }
      break;
    case 5:
    case 6: {
      MemberCallbackRecord cb = target_021ef7c0[42];
      cb.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(scene + 67440) = cb;
    }
      {
        MemberCallbackRecord cb = target_021ef7c0[98];
        cb.encodedThisAdjustment -= 112;
        *(MemberCallbackRecord *)(scene + 67808) = cb;
      }
      target_0200ea20(scene + 0x10874, target_021a2be0 == 0);
      scene[0x10894] |= 128;
      break;
    }
  }
  target_021e9ab0(scene, scene + 0x1062c, active, callback);
  for (int i = 0; i < 2; i++) {
    u8 *widget = scene + 0x10704 + i * 368;
    target_0200ea20(widget, 1);
    target_0200ee2c(widget, active);
  }
}
