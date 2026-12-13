/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowShipFinaleBox ov016_021e1694_usa_RestoreSceneWidgetPriorities
#define UpdateSceneWidgetMotion target_021e2c14
#define SetWidgetListVisibility target_020116a4
#define SetControlVisibility target_0200ea20
#define gNoCallback target_020bfc00
#define LoadTileResourceAt target_02008fac
#define gScreens target_020c94f4
#define gBgLayers target_021a0ad0
/* NAMES END */
#include "wwdiy/ship_screen.h"
typedef unsigned char u8;
extern "C" {
extern SceneCallback gShipCallbacks[], gNoCallback;
void SetWidgetListVisibility(ShipList *, int), SetControlVisibility(void *, int),
    LoadTileResourceAt(BgLayer *, int, BgLayer *);
}
extern "C" void UpdateSceneWidgetMotion(ShipScreen *, ShipList *);
/* ShipSprite.attributes as bit fields: writing the priority this way
 * compiles to the retail code. */
struct Attribute {
  unsigned short low : 10, priority : 2, high : 4;
};

/* SHIP_CB_FINALE_BOX, the timer's `done`: turns BG2 of both screens off
 * again and loads ShipTCT0 / ShipTCB0 on sub BG0 / main BG0, shows the
 * finale sprites (without the second package, [7] and [8]) at priority 2,
 * starts finaleList moving (UpdateSceneWidgetMotion) with the screens
 * following it (SHIP_CB_FINALE_SCROLL) and SHIP_CB_FINALE_LIFT at its end,
 * and starts list8A58 and the truck the same way. */
extern "C" void ShowShipFinaleBox(ShipScreen *ship,
                                             ShipWidget *timer) {
  gScreens[SCREEN_SUB].unknown6C = 2;
  gScreens[SCREEN_SUB].layers &= ~SCREEN_LAYER_BG2;
  gScreens[SCREEN_MAIN].layers &= ~SCREEN_LAYER_BG2;
  LoadTileResourceAt(&gSubBg0, 0, &ship->tilemaps[SHIP_TILEMAP_TCT0]);
  LoadTileResourceAt(gBgLayers, 0, &ship->tilemaps[SHIP_TILEMAP_TCB0]);
  timer->keyframe = gNoCallback;
  timer->done = gNoCallback;
  SetWidgetListVisibility(&ship->finaleList, 1);
  SetControlVisibility(&ship->finale[7], 0);
  SetControlVisibility(&ship->finale[8], 0);
  ((Attribute *)&ship->finale[0].attributes)->priority = 2;
  ((Attribute *)&ship->finale[1].attributes)->priority = 2;
  ((Attribute *)&ship->finale[2].attributes)->priority = 2;
  ((Attribute *)&ship->finale[3].attributes)->priority = 2;
  ((Attribute *)&ship->finale[4].attributes)->priority = 2;
  UpdateSceneWidgetMotion(ship, &ship->finaleList);
  SHIP_SET_CALLBACK(ship->finaleList.step, SHIP_CB_FINALE_SCROLL);
  SHIP_SET_CALLBACK(ship->finaleList.done, SHIP_CB_FINALE_LIFT);
  SetWidgetListVisibility(&ship->list8A58, 1);
  UpdateSceneWidgetMotion(ship, &ship->list8A58);
  SetControlVisibility(&ship->truckList, 1);
  SetWidgetListVisibility(&ship->truckList, 1);
  UpdateSceneWidgetMotion(ship, &ship->truckList);
}
