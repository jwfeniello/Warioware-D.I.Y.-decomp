/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartShipFinaleTiles ov016_021e1484_usa_InitializeScenePulseLayers
#define LoadTileResourceAt target_02008fac
#define StartWidgetMotion target_0200d78c
#define gNoCallback target_020bfc00
#define gScreens target_020c94f4
#define UpdateAnimationTimer target_0200d814
#define gBgLayers target_021a0ad0
/* NAMES END */
#include "wwdiy/ship_screen.h"
typedef unsigned char u8;
extern "C" {
extern SceneCallback gShipCallbacks[], gNoCallback;
void UpdateAnimationTimer(u8 *),
    StartWidgetMotion(u8 *, unsigned short, int, int, int, int, int),
    LoadTileResourceAt(BgLayer *, int, BgLayer *);
}

/* SHIP_CB_FINALE_START, the timer's `done` 30 frames into the shipping
 * animation (InitializeSceneSelectionWidgets): turns on BG2 of both
 * screens, loads ShipTCT2 / ShipTCT1 on sub BG0 / BG2 and ShipTCB2 /
 * ShipTCB1 on main BG0 / BG2, and runs the timer through keyframes at
 * frames 0, 15-45 (every 5, flag 8) and 50: each keyframe toggles the tile
 * frame (SHIP_CB_TOGGLE_TILE_FRAME), the end shows the box
 * (SHIP_CB_FINALE_BOX). */
extern "C" void StartShipFinaleTiles(ShipScreen *ship,
                                           ShipWidget *timer) {
  int i;
  gScreens[SCREEN_SUB].unknown6C = 0;
  gScreens[SCREEN_SUB].layers |= SCREEN_LAYER_BG2;
  gScreens[SCREEN_MAIN].layers |= SCREEN_LAYER_BG2;
  LoadTileResourceAt(&gSubBg0, 0, &ship->tilemaps[SHIP_TILEMAP_TCT2]);
  LoadTileResourceAt(&gSubBg2, 0, &ship->tilemaps[SHIP_TILEMAP_TCT1]);
  LoadTileResourceAt(gBgLayers, 0, &ship->tilemaps[SHIP_TILEMAP_TCB2]);
  LoadTileResourceAt(&gMainBg2, 0, &ship->tilemaps[SHIP_TILEMAP_TCB1]);
  timer->step = gNoCallback;
  timer->done = gNoCallback;
  ship->animationStep = 0;
  u8 *track = ship->timer.motion;
  if (track) {
    UpdateAnimationTimer(track);
    StartWidgetMotion(track, 0, -1, 0, 0, 0, 0);
    for (i = 15; i < 50; i += 5)
      StartWidgetMotion(track, i, -1, 0, 0, 0, 8);
    StartWidgetMotion(track, 50, -1, 0, 0, 0, 0);
  }
  SHIP_SET_CALLBACK(ship->timer.keyframe, SHIP_CB_TOGGLE_TILE_FRAME);
  SHIP_SET_CALLBACK(ship->timer.done, SHIP_CB_FINALE_BOX);
}
