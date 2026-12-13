/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartShippingAnimation ov016_021e2abc_usa_InitializeSceneSelectionWidgets
#define SetControlVisibility target_0200ea20
#define LoadTileResourceAt target_02008fac
#define RestartControlAnimation target_0200f274
#define ShipCreation target_021e0694
#define gScreens target_020c94f4
#define gBgLayers target_021a0ad0
/* NAMES END */
#include "wwdiy/ship_screen.h"
typedef unsigned char u8;
extern "C" {
extern SceneCallback gShipCallbacks[];
void LoadTileResourceAt(BgLayer *, int, BgLayer *), SetControlVisibility(void *, int),
    RestartControlAnimation(ShipWidget *, int), ShipCreation(ShipScreen *);
}

/* Starts the shipping animation (page SHIP_PAGE_SHIPPING): loads ShipTCT0
 * on sub BG0 and ShipTCB0 on main BG0, shows finaleList and list8A58 with
 * their sprites hidden, hides the truck, runs the timer 30 frames to
 * SHIP_CB_FINALE_START, and ships the creation (saving starts; saveDone is
 * set when it ends). */
extern "C" void StartShippingAnimation(ShipScreen *ship) {
  gScreens[SCREEN_SUB].unknown64 = 1;
  *(int *)((u8 *)&gScreens[SCREEN_MAIN] + 0x114) = 0;
  LoadTileResourceAt(&gSubBg0, 0, &ship->tilemaps[SHIP_TILEMAP_TCT0]);
  LoadTileResourceAt(gBgLayers, 0, &ship->tilemaps[SHIP_TILEMAP_TCB0]);
  SetControlVisibility(&ship->finaleList, 1);
  SetControlVisibility(&ship->list8A58, 1);
  SetControlVisibility(&ship->truckList, 0);
  for (int i = 0; i < SHIP_FINALE_SPRITES; i++) {
    ShipSprite *sprite = &ship->finale[i];
    SetControlVisibility(sprite, 0);
    sprite->imageF4 = 0;
  }
  ShipSprite *sprite = &ship->sprite8B30[0];
  SetControlVisibility(sprite, 0);
  sprite->imageF4 = 0;
  for (int i = 0; i < SHIP_TRUCK_SPRITES; i++)
    ship->truck[i].imageF4 = 0;
  SetControlVisibility(&ship->timer, 1);
  RestartControlAnimation(&ship->timer, 30);
  SHIP_SET_CALLBACK(ship->timer.done, SHIP_CB_FINALE_START);
  ship->saveDone = 0;
  ShipCreation(ship);
}
