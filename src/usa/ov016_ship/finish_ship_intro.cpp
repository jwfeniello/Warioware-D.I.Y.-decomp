#include "wwdiy/ship_screen.h"
typedef unsigned char u8;
extern "C" {
extern SceneCallback gNoCallback;
extern SceneCallback gShipCallbacks[];
void SetControlVisibility(ShipSprite *, int);
void StartDisplayFade(SceneFade *, int, int, int, int);
}

/* SHIP_CB_INTRO_END, preview[2]'s `done`: hides the intro's sprites
 * (preview[0]-[2]), shows the shape (preview[3]) and fades out and in to
 * the package page (SHIP_CB_OPEN_FIRST_PAGE). */
extern "C" void FinishShipIntro(ShipScreen *ship,
                                                ShipSprite *sprite) {
  sprite->done = gNoCallback;
  SetControlVisibility(&ship->preview[0], 0);
  SetControlVisibility(&ship->preview[1], 0);
  SetControlVisibility(&ship->preview[2], 0);
  SetControlVisibility(&ship->preview[3], 1);
  ship->nextPage = SHIP_PAGE_PACKAGE;
  ship->fade.engines = 16;
  StartDisplayFade(&ship->fade, SCENE_FADE_OUT, SHIP_FADE_FRAMES, 8, 1);
  SHIP_SET_CALLBACK(ship->fade.done, SHIP_CB_OPEN_FIRST_PAGE);
}
