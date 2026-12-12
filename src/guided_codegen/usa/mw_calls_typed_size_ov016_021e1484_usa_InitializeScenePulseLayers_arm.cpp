/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitializeScenePulseLayers ov016_021e1484_usa_InitializeScenePulseLayers
#define LoadTileResourceAt target_02008fac
#define gScreens target_020c94f4
#define StartWidgetMotion target_0200d78c
#define gNoCallback target_020bfc00
#define UpdateAnimationTimer target_0200d814
#define gBgLayers target_021a0ad0
#define SetWidgetListVisibility target_020116a4
#define SaveWidgetPositionAndReset target_0200ee98
#define SetControlVisibility target_0200ea20
#define RestartControlAnimation target_0200f274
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
extern "C" {
extern u8 target_021a0b20[], gBgLayers[], target_021a0af8[];
}

extern "C" void InitializeScenePulseLayers(u8 *s,
                                                              u8 *widget) {
  int i;
  gScreens[101] = 0;
  gScreens[78] |= 4;
  gScreens[4] |= 4;
  LoadTileResourceAt(target_021a0b20, 0, s + 0x2560);
  LoadTileResourceAt(target_021a0b48, 0, s + 0x254c);
  LoadTileResourceAt(gBgLayers, 0, s + 0x25d8);
  LoadTileResourceAt(target_021a0af8, 0, s + 0x25c4);
  *(MemberCallbackRecord *)(widget + 92) = gNoCallback;
  *(MemberCallbackRecord *)(widget + 180) = gNoCallback;
  *(int *)(s + 0xc6e0) = 0;
  u8 *track = s + 0x907c;
  if (track) {
    UpdateAnimationTimer(track);
    StartWidgetMotion(track, 0, -1, 0, 0, 0, 0);
    for (i = 15; i < 50; i += 5)
      StartWidgetMotion(track, i, -1, 0, 0, 0, 8);
    StartWidgetMotion(track, 50, -1, 0, 0, 0, 0);
  }
  {
    MemberCallbackRecord action = target_021e53f0[51];
    action.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0x90fc) = action;
  }
  {
    MemberCallbackRecord action = target_021e53f0[52];
    action.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0x910c) = action;
  }
}
