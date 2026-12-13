/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressShipBack ov016_021e0a94_usa_DispatchSceneRecordAction
#define ActivateButtonAndPlaySound target_02037bd4
#define SetAnimationActive target_0200ee2c
#define RestartControlAnimation target_0200f274
#define SlideCaseOut target_02042710
#define ShowControlWithParams target_02012198
/* NAMES END */
#include "wwdiy/ship_screen.h"
typedef unsigned char u8;
extern "C" {
extern SceneCallback gShipCallbacks[];
void ActivateButtonAndPlaySound(ShipScreen *, ShipSprite *, int, int, int), SetAnimationActive(void *, int),
    RestartControlAnimation(SceneList *, int), SlideCaseOut(ShipCase *),
    ShowControlWithParams(SceneFade *, int, int, int, int);
}

/* The back button and the keyboard's cancel (SHIP_CB_KEYBOARD_CANCEL):
 * locks the screen and goes to the previous page. From the logo and lock
 * pages: shows the button pressed, disables SceneBase.widgets[0] and runs
 * the control for 8 frames, whose `done` opens the page. From the
 * description page: hides the package case (SlideCaseOut;
 * SHIP_CB_ZOOM_OUT zooms back when it ends) and fades out and in to the
 * lock page. */
extern "C" void PressShipBack(ShipScreen *ship,
                                          ShipSprite *button) {
  ship->base.control.flags |= SCENE_CONTROL_LOCKED;
  switch (ship->page) {
  case SHIP_PAGE_LOGO:
    ActivateButtonAndPlaySound(ship, button, 0, 1, 0);
    ship->nextPage = SHIP_PAGE_PACKAGE;
    SetAnimationActive(&ship->base.widgets[0], 0);
    RestartControlAnimation(&ship->base.control, 8);
    SHIP_SET_CALLBACK(ship->base.control.done, SHIP_CB_BACK_TO_PACKAGE);
    break;
  case SHIP_PAGE_LOCK:
    ActivateButtonAndPlaySound(ship, button, 0, 1, 0);
    ship->nextPage = SHIP_PAGE_LOGO;
    SetAnimationActive(&ship->base.widgets[0], 0);
    RestartControlAnimation(&ship->base.control, 8);
    SHIP_SET_CALLBACK(ship->base.control.done, SHIP_CB_BACK_TO_LOGO);
    break;
  case SHIP_PAGE_DESCRIPTION:
    ship->nextPage = SHIP_PAGE_LOCK;
    SlideCaseOut(&ship->packageCase);
    SHIP_SET_CALLBACK(ship->packageCase.done, SHIP_CB_ZOOM_OUT);
    ship->fade.engines = 16;
    ShowControlWithParams(&ship->fade, SCENE_FADE_OUT, SHIP_FADE_FRAMES, 8, 1);
    SHIP_SET_CALLBACK(ship->fade.done, SHIP_CB_OPEN_PAGE_BACK);
    break;
  }
}
