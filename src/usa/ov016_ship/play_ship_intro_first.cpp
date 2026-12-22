#include "wwdiy/ship_screen.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_lib_nitro.h"
#include "wwdiy/decls/main_script.h"
typedef unsigned char u8;
extern "C" {
extern SceneCallback gNoCallback;
extern SceneCallback gShipCallbacks[];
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
