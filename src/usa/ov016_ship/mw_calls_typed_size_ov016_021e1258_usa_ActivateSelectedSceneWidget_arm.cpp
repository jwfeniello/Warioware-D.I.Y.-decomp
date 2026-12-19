/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayShipIntroFirst ov016_021e1258_usa_ActivateSelectedSceneWidget
#define gNoCallback target_020bfc00
#define SetControlVisibility target_0200ea20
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

/* SHIP_CB_INTRO_FIRST, preview[0]'s `done` after the intro's first 30
 * frames (ConfigureSceneDisplayControls): shows preview[0] and runs it for as long as its animation for the kind lasts
 * (the animation index from its layout row, the frame times summed from
 * Ship0.NANR), then SHIP_CB_INTRO_SECOND. */
extern "C" void PlayShipIntroFirst(ShipScreen *ship,
                                                     ShipSprite *sprite) {
  sprite->done = gNoCallback;
  SetControlVisibility(&ship->preview[0], 1);
  ship->preview[0].imageF4 = 1;
  unsigned short value = GetAnimationFrameCount(NNS_G2dGetAnimSequenceByIdx(
      (void *)ship->sprites[0].animations,
      ((unsigned short *)ship->preview[0].layout + gShipKind)[SHIP_LAYOUT_ANIMATIONS]));
  StartMotionDelay(&ship->preview[0], value);
  SHIP_SET_CALLBACK(ship->preview[0].done, SHIP_CB_INTRO_SECOND);
}
