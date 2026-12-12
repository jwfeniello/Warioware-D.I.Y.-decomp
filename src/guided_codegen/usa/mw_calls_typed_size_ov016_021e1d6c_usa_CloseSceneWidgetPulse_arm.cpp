/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CloseSceneWidgetPulse ov016_021e1d6c_usa_CloseSceneWidgetPulse
#define gNoCallback target_020bfc00
#define SetControlVisibility target_0200ea20
#define gScreens target_020c94f4
#define StartWidgetMotion target_0200d78c
#define RestartControlAnimation target_0200f274
#define AnimateSceneWidgetExit target_021e2d30
#define SetWidgetListVisibility target_020116a4
#define UpdateAnimationTimer target_0200d814
#define PlaySoundEffect target_02005ba4
#define ShowNextWidgetPair target_021e1f44
#define SaveWidgetPositionAndReset target_0200ee98
#define LoadTileResourceAt target_02008fac
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_021e53f0[], gNoCallback;
extern int gScreens[];
extern u8 target_021a0b48[], target_0219f010[];
void SetWidgetListVisibility(u8 *, int), SaveWidgetPositionAndReset(u8 *),
    SetControlVisibility(u8 *, int), UpdateAnimationTimer(u8 *),
    StartWidgetMotion(u8 *, unsigned short, int, int, int, int, int),
    RestartControlAnimation(u8 *, int), LoadTileResourceAt(u8 *, int, u8 *),
    PlaySoundEffect(u8 *, int);
}
extern "C" {
void AnimateSceneWidgetExit(u8 *, u8 *), ShowNextWidgetPair(u8 *, u8 *);
}

extern "C" void CloseSceneWidgetPulse(u8 *s, u8 *widget) {
  ((volatile int *)gScreens)[78] =
      (((volatile int *)gScreens)[78] | 1) & ~4;
  {
    int fn = ((volatile int *)&gNoCallback)[0],
        adj = ((volatile int *)&gNoCallback)[1];
    ((int *)(widget + 92))[0] = fn;
    ((int *)(widget + 92))[1] = adj;
  }
  {
    int fn = ((volatile int *)&gNoCallback)[0],
        adj = ((volatile int *)&gNoCallback)[1];
    ((int *)(widget + 180))[0] = fn;
    ((int *)(widget + 180))[1] = adj;
  }
  SetWidgetListVisibility(s + 0x64b8, 1);
  SetControlVisibility(s + 0x6fa0, 0);
  SetControlVisibility(s + 0x7110, 0);
  *(unsigned short *)(s + 0x6864) &= ~0xc00;
  *(unsigned short *)(s + 0x69d4) &= ~0xc00;
  AnimateSceneWidgetExit(s, s + 0x6700);
  AnimateSceneWidgetExit(s, s + 0x6870);
  *(int *)(s + 0xc6e0) = 0;
  ShowNextWidgetPair(s, s + 0x7280);
  SetControlVisibility(s + 0x7280, 1);
  u8 *track = s + 0x72a4;
  if (track) {
    UpdateAnimationTimer(track);
    StartWidgetMotion(track, 0, -1, 0, 0, 0, 1);
    StartWidgetMotion(track, 8, -1, 0, 0, 0, 9);
    track[8] |= 2;
  } else
    RestartControlAnimation(s + 0x7280, 60);
  {
    MemberCallbackRecord action = target_021e53f0[39];
    action.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0x7324) = action;
  }
  RestartControlAnimation(s + 56, 60);
  {
    MemberCallbackRecord action = target_021e53f0[38];
    action.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0xec) = action;
  }
  PlaySoundEffect(s + 0x120, 243);
  *(int *)(target_0219f010 + 216) = 0;
  target_0219f010[211] = 0;
}
