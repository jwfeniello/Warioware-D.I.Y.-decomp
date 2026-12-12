/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayTimedWidgetSequence ov016_021e18f0_usa_PlayTimedWidgetSequence
#define StartWidgetMotionDefault target_0200d75c
#define gScreens target_020c94f4
#define gNoCallback target_020bfc00
#define PushAnimationKeyframe target_0200d7bc
#define UpdateAnimationTimer target_0200d814
#define UpdateWidgetAbsoluteYAnimation target_021e1868
#define RestartControlAnimation target_0200f274
#define GetArrayElement16 target_02088374
#define SumAnimFrameDurations target_0204f2b4
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
typedef unsigned short u16;
extern "C" {
extern int gScreens[];
extern MemberCallbackRecord gNoCallback, target_021e53f0[];
void UpdateWidgetAbsoluteYAnimation(u8 *, u8 *), UpdateAnimationTimer(u8 *),
    StartWidgetMotionDefault(u8 *, u16, int, int, int, int),
    PushAnimationKeyframe(u8 *, u16, int, int, int, int, int, int),
    RestartControlAnimation(u8 *, u16);
void *GetArrayElement16(void *, u16);
int SumAnimFrameDurations(void *);
}

extern "C" void PlayTimedWidgetSequence(u8 *s, u8 *widget) {
  UpdateWidgetAbsoluteYAnimation(s, widget);
  gScreens[78] = gScreens[78] | 1;
  gScreens[4] = ((volatile int *)gScreens)[4] | 5;
  {
    int fn = ((volatile int *)&gNoCallback)[0],
        adjustment = ((volatile int *)&gNoCallback)[1];
    ((int *)(widget + 92))[0] = fn;
    ((int *)(widget + 92))[1] = adjustment;
  }
  {
    int fn = ((volatile int *)&gNoCallback)[0],
        adjustment = ((volatile int *)&gNoCallback)[1];
    ((int *)(widget + 180))[0] = fn;
    ((int *)(widget + 180))[1] = adjustment;
  }
  *(int *)(s + 0x6f24) = 1;
  u16 duration = 0;
  u8 *clip = *(u8 **)(s + 0x6e34);
  if (clip)
    duration = SumAnimFrameDurations(
        GetArrayElement16(*(void **)(s + 0x24d4), *(u16 *)(clip + 8)));
  UpdateAnimationTimer(s + 0x6a04);
  StartWidgetMotionDefault(s + 0x6a04, 0, -1, 0, 0, 0);
  PushAnimationKeyframe(s + 0x6a04, 20, -1, 0, 0, 0, 1, 245);
  PushAnimationKeyframe(s + 0x6a04, 46, -1, 0, 0, 0, 1, 246);
  PushAnimationKeyframe(s + 0x6a04, 72, -1, 0, 0, 0, 1, 247);
  PushAnimationKeyframe(s + 0x6a04, duration, -1, 0, 0, 1, 1, 248);
  StartWidgetMotionDefault(s + 0x6a04, duration + 10, -1, 0, -16, 1);
  UpdateAnimationTimer(s + 0x6b74);
  StartWidgetMotionDefault(s + 0x6b74, 0, -1, 0, 0, 0);
  StartWidgetMotionDefault(s + 0x6b74, duration, -1, 0, 0, 1);
  StartWidgetMotionDefault(s + 0x6b74, duration + 10, -1, 0, 16, 1);
  RestartControlAnimation(s + 56, duration + 40);
  {
    MemberCallbackRecord action = target_021e53f0[25];
    action.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0xec) = action;
  }
}
