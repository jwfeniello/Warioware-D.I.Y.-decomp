/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetMenuActionButtons ov002_021e9c2c_usa_SetMenuActionButtons
#define InitMenuButtonFromLayout target_021e9a6c
#define SetWidgetPositionY target_0200f610
#define SetControlVisibility target_0200ea20
#define SetControlOffsetYAndRefresh target_0200f67c
#define SetWidgetPositionX target_0200f5e0
#define SetAnimationActive target_0200ee2c
#define ResetWidgetCallbacks target_021e9ab0
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_021ef7c0[];
extern int target_021a2c60, target_021a2be0;
extern u8 target_021a2b67, target_021efff0[], target_021ed51c[],
    target_021ed55c[], target_021f0030[];
void InitMenuButtonFromLayout(u8 *, u8 *, u8 *), SetControlOffsetYAndRefresh(u8 *, int),
    SetWidgetPositionX(u8 *, int), SetWidgetPositionY(u8 *, int),
    SetControlVisibility(u8 *, int), SetAnimationActive(u8 *, int),
    ResetWidgetCallbacks(u8 *, u8 *, int, MemberCallbackRecord);
}

extern "C" void
SetMenuActionButtons(u8 *scene, int active, int mode,
                                        MemberCallbackRecord callback) {
  if (active) {
    switch (mode) {
    case 2:
      if (target_021a2c60 == 2 && !target_021a2b67) {
        InitMenuButtonFromLayout(scene, scene + 67332, target_021efff0);
        {
          MemberCallbackRecord cb = target_021ef7c0[11];
          cb.encodedThisAdjustment -= 112;
          *(MemberCallbackRecord *)(scene + 67440) = cb;
        }
      } else {
        InitMenuButtonFromLayout(scene, scene + 67332, target_021ed51c);
        {
          MemberCallbackRecord cb = target_021ef7c0[127];
          cb.encodedThisAdjustment -= 112;
          *(MemberCallbackRecord *)(scene + 67440) = cb;
        }
        SetControlOffsetYAndRefresh(scene + 0x10704, 58);
      }
      InitMenuButtonFromLayout(scene, scene + 67700, target_021ed55c);
      {
        MemberCallbackRecord cb = target_021ef7c0[20];
        cb.encodedThisAdjustment -= 112;
        *(MemberCallbackRecord *)(scene + 67808) = cb;
      }
      SetWidgetPositionX(scene + 0x10874, 58);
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
        InitMenuButtonFromLayout(scene, scene + 67332, target_021ed51c);
        {
          MemberCallbackRecord cb = target_021ef7c0[10];
          cb.encodedThisAdjustment -= 112;
          *(MemberCallbackRecord *)(scene + 67440) = cb;
        }
        InitMenuButtonFromLayout(scene, scene + 67700, target_021f0030);
        {
          MemberCallbackRecord cb = target_021ef7c0[146];
          cb.encodedThisAdjustment -= 112;
          *(MemberCallbackRecord *)(scene + 67808) = cb;
        }
        SetWidgetPositionY(scene + 0x10874, 32);
        scene[0x10894] |= 128;
      } else {
        InitMenuButtonFromLayout(scene, scene + 67332, target_021efff0);
        {
          MemberCallbackRecord cb = target_021ef7c0[105];
          cb.encodedThisAdjustment -= 112;
          *(MemberCallbackRecord *)(scene + 67440) = cb;
        }
        InitMenuButtonFromLayout(scene, scene + 67700, target_021f0030);
        {
          MemberCallbackRecord cb = target_021ef7c0[102];
          cb.encodedThisAdjustment -= 112;
          *(MemberCallbackRecord *)(scene + 67808) = cb;
        }
        SetWidgetPositionY(scene + 0x10874, 32);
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
      SetControlVisibility(scene + 0x10874, target_021a2be0 == 0);
      scene[0x10894] |= 128;
      break;
    }
  }
  ResetWidgetCallbacks(scene, scene + 0x1062c, active, callback);
  for (int i = 0; i < 2; i++) {
    u8 *widget = scene + 0x10704 + i * 368;
    SetControlVisibility(widget, 1);
    SetAnimationActive(widget, active);
  }
}
