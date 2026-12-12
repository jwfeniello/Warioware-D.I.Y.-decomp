/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetMenuSecondaryActionButtons ov002_021e9fe4_usa_SetMenuSecondaryActionButtons
#define SetControlVisibility target_0200ea20
#define InitMenuButtonFromLayout target_021e9a6c
#define SetEntryAnimation target_02011960
#define EnableButtonAndRefresh target_0200e47c
#define CloseControlIfOpen target_0200e4a4
#define ResetWidgetCallbacks target_021e9ab0
#define IsCurrentEntryFlagSet target_021ec6a8
#define IsValidArchiveHeader target_0202da58
#define SetControlOffsetYAndRefresh target_0200f67c
#define SetWidgetPositionX target_0200f5e0
#define SetWidgetPositionY target_0200f610
#define SetAnimationActive target_0200ee2c
#define gSaveManager target_021a2d24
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
extern "C" {
extern int target_021a2c04;
extern u8 target_021f064c[], target_021f068c[], target_021f0070[],
    target_021f00b0[], target_021a5d24[], gSaveManager[];
int IsCurrentEntryFlagSet(u8 *), IsValidArchiveHeader(u8 *);
void SetEntryAnimation(u8 *, int, int), EnableButtonAndRefresh(u8 *),
    CloseControlIfOpen(u8 *);
}

extern "C" void SetMenuSecondaryActionButtons(
    u8 *scene, int active, int mode, MemberCallbackRecord callback) {
  if (active) {
    switch (mode) {
    case 4:
      InitMenuButtonFromLayout(scene, scene + 68652, target_021f064c);
      InitMenuButtonFromLayout(scene, scene + 69020, target_021f068c);
      SetControlVisibility(scene + 68652,
                      target_021a2c60 == 0 && target_021a2be0 == 0);
      SetControlVisibility(scene + 69020, IsCurrentEntryFlagSet(scene));
      {
        MemberCallbackRecord cb = target_021ef7c0[40];
        cb.encodedThisAdjustment -= 112;
        *(MemberCallbackRecord *)(scene + 68760) = cb;
      }
      {
        MemberCallbackRecord cb = target_021ef7c0[14];
        cb.encodedThisAdjustment -= 112;
        *(MemberCallbackRecord *)(scene + 69128) = cb;
      }
      {
        MemberCallbackRecord cb = target_021ef7c0[38];
        cb.encodedThisAdjustment -= 112;
        *(MemberCallbackRecord *)(scene + 68392) = cb;
      }
      {
        MemberCallbackRecord cb = target_021ef7c0[4];
        cb.encodedThisAdjustment -= 112;
        *(MemberCallbackRecord *)(scene + 69496) = cb;
      }
      SetEntryAnimation(scene + 0x10f0c, target_021a2c04, 0);
      break;
    case 5:
      SetControlVisibility(scene + 69020, 0);
      SetControlVisibility(scene + 68652, 0);
      {
        MemberCallbackRecord cb = target_021ef7c0[89];
        cb.encodedThisAdjustment -= 112;
        *(MemberCallbackRecord *)(scene + 68760) = cb;
      }
      {
        MemberCallbackRecord cb = target_021ef7c0[12];
        cb.encodedThisAdjustment -= 112;
        *(MemberCallbackRecord *)(scene + 68392) = cb;
      }
      {
        MemberCallbackRecord cb = target_021ef7c0[34];
        cb.encodedThisAdjustment -= 112;
        *(MemberCallbackRecord *)(scene + 69496) = cb;
      }
      SetEntryAnimation(scene + 0x10f0c, 0, 0);
      break;
    case 7:
      InitMenuButtonFromLayout(scene, scene + 68652, target_021f0070);
      InitMenuButtonFromLayout(scene, scene + 69020, target_021f00b0);
      SetControlVisibility(scene + 68652, 1);
      SetControlVisibility(scene + 69020, 1);
      {
        MemberCallbackRecord cb = target_021ef7c0[33];
        cb.encodedThisAdjustment -= 112;
        *(MemberCallbackRecord *)(scene + 68760) = cb;
      }
      {
        MemberCallbackRecord cb = target_021ef7c0[80];
        cb.encodedThisAdjustment -= 112;
        *(MemberCallbackRecord *)(scene + 69128) = cb;
      }
      {
        MemberCallbackRecord cb = target_021ef7c0[32];
        cb.encodedThisAdjustment -= 112;
        *(MemberCallbackRecord *)(scene + 68392) = cb;
      }
      {
        MemberCallbackRecord cb = target_021ef7c0[31];
        cb.encodedThisAdjustment -= 112;
        *(MemberCallbackRecord *)(scene + 69496) = cb;
      }
      SetEntryAnimation(scene + 0x10f0c, 0, 0);
      break;
    }
  }
  ResetWidgetCallbacks(scene, scene + 0x109e4, active, callback);
  u8 *p = target_021a5d24;
  if ((int)p && IsValidArchiveHeader(p)) {
    EnableButtonAndRefresh(scene + 68652);
    EnableButtonAndRefresh(scene + 69020);
    EnableButtonAndRefresh(scene + 69388);
  } else {
    CloseControlIfOpen(scene + 68652);
    CloseControlIfOpen(scene + 69020);
    CloseControlIfOpen(scene + 69388);
  }
}
