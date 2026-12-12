/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartSceneWidgetPulse ov016_021e1b58_usa_StartSceneWidgetPulse
#define gNoCallback target_020bfc00
#define StartWidgetMotion target_0200d78c
#define gScreens target_020c94f4
#define SaveWidgetPositionAndReset target_0200ee98
#define SetControlVisibility target_0200ea20
#define SetWidgetListVisibility target_020116a4
#define UpdateAnimationTimer target_0200d814
#define RestartControlAnimation target_0200f274
#define LoadTileResourceAt target_02008fac
#define PlaySoundEffect target_02005ba4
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

extern "C" void StartSceneWidgetPulse(u8 *s, u8 *widget) {
  int i;
  ((volatile int *)gScreens)[78] =
      (((volatile int *)gScreens)[78] | 4) & ~1;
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
  SetWidgetListVisibility(s + 0x64b8, 0);
  SaveWidgetPositionAndReset(s + 0x69e0);
  SaveWidgetPositionAndReset(s + 0x6b50);
  SetControlVisibility(s + 0x6fa0, 1);
  SetControlVisibility(s + 0x7110, 1);
  *(int *)(s + 0xc6e0) = 0;
  u8 *track = s + 0x907c;
  if (track) {
    UpdateAnimationTimer(track);
    StartWidgetMotion(track, 0, -1, 0, 0, 0, 0);
    for (i = 15; i < 60; i += 15)
      StartWidgetMotion(track, i, -1, 0, 0, 0, 8);
    StartWidgetMotion(track, 60, -1, 0, 0, 0, 0);
  } else
    RestartControlAnimation(s + 0x9058, 60);
  {
    MemberCallbackRecord action = target_021e53f0[48];
    action.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0x90fc) = action;
  }
  {
    MemberCallbackRecord action = target_021e53f0[40];
    action.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0x910c) = action;
  }
  LoadTileResourceAt(target_021a0b48, 0, s + 0x2588);
  PlaySoundEffect(s + 0x120, 369);
  *(int *)(target_0219f010 + 216) = 63;
  target_0219f010[211] = 1;
}
