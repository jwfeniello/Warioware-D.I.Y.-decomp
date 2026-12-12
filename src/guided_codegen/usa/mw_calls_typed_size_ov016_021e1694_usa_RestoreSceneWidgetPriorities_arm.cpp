/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestoreSceneWidgetPriorities ov016_021e1694_usa_RestoreSceneWidgetPriorities
#define gScreens target_020c94f4
#define SetWidgetListVisibility target_020116a4
#define SetControlVisibility target_0200ea20
#define UpdateSceneWidgetMotion target_021e2c14
#define gNoCallback target_020bfc00
#define LoadTileResourceAt target_02008fac
#define gBgLayers target_021a0ad0
#define SaveWidgetPositionAndReset target_0200ee98
#define UpdateAnimationTimer target_0200d814
#define StartWidgetMotion target_0200d78c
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
extern "C" void UpdateSceneWidgetMotion(u8 *, u8 *);
struct Attribute {
  unsigned short low : 10, priority : 2, high : 4;
};

extern "C" void RestoreSceneWidgetPriorities(u8 *s,
                                                                u8 *widget) {
  gScreens[101] = 2;
  gScreens[78] &= ~4;
  gScreens[4] &= ~4;
  LoadTileResourceAt(target_021a0b20, 0, s + 0x2538);
  LoadTileResourceAt(gBgLayers, 0, s + 0x25b0);
  *(MemberCallbackRecord *)(widget + 164) = gNoCallback;
  *(MemberCallbackRecord *)(widget + 180) = gNoCallback;
  SetWidgetListVisibility(s + 0x64b8, 1);
  SetControlVisibility(s + 0x6fa0, 0);
  SetControlVisibility(s + 0x7110, 0);
  ((Attribute *)(s + 0x66f4))->priority = 2;
  ((Attribute *)(s + 0x6864))->priority = 2;
  ((Attribute *)(s + 0x69d4))->priority = 2;
  ((Attribute *)(s + 0x6b44))->priority = 2;
  ((Attribute *)(s + 0x6cb4))->priority = 2;
  UpdateSceneWidgetMotion(s, s + 0x64b8);
  {
    MemberCallbackRecord action = target_021e53f0[23];
    action.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0x6514) = action;
  }
  {
    MemberCallbackRecord action = target_021e53f0[47];
    action.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0x656c) = action;
  }
  SetWidgetListVisibility(s + 0x8a58, 1);
  UpdateSceneWidgetMotion(s, s + 0x8a58);
  SetControlVisibility(s + 0x8ca0, 1);
  SetWidgetListVisibility(s + 0x8ca0, 1);
  UpdateSceneWidgetMotion(s, s + 0x8ca0);
}
