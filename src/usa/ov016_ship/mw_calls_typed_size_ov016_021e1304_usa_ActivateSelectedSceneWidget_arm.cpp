/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayShipIntroSecond ov016_021e1304_usa_ActivateSelectedSceneWidget
#define SetControlVisibility target_0200ea20
#define gNoCallback target_020bfc00
#define StartMotionDelay target_0200f274
#define GetAnimationFrameCount target_0204f2b4
#define NNS_G2dGetAnimSequenceByIdx target_02088374
/* NAMES END */
#include "wwdiy/ship_screen.h"
typedef unsigned char u8;
extern "C" {
extern SceneCallback gNoCallback;
extern int gShipKind;
extern SceneCallback gShipCallbacks[];
void SetControlVisibility(ShipSprite *, int), StartMotionDelay(ShipSprite *, unsigned short);
int GetAnimationFrameCount(int), NNS_G2dGetAnimSequenceByIdx(void *, unsigned short);
}

/* SHIP_CB_INTRO_SECOND, preview[0]'s `done`: shows preview[1] and [2] and
 * runs [2] for as long as its animation for the kind lasts, then
 * SHIP_CB_INTRO_END. */
extern "C" void PlayShipIntroSecond(ShipScreen *ship,
                                                     ShipSprite *sprite) {
  sprite->done = gNoCallback;
  SetControlVisibility(&ship->preview[1], 1);
  SetControlVisibility(&ship->preview[2], 1);
  ship->preview[1].imageF4 = 1;
  ship->preview[2].imageF4 = 1;
  unsigned short value = GetAnimationFrameCount(NNS_G2dGetAnimSequenceByIdx(
      (void *)ship->sprites[0].animations,
      ((unsigned short *)ship->preview[2].layout + gShipKind)[SHIP_LAYOUT_ANIMATIONS]));
  StartMotionDelay(&ship->preview[2], value);
  SHIP_SET_CALLBACK(ship->preview[2].done, SHIP_CB_INTRO_END);
}
