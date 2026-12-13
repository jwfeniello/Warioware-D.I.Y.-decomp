/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CloseShipFinaleBox ov016_021e1b58_usa_StartSceneWidgetPulse
#define gNoCallback target_020bfc00
#define StartWidgetMotion target_0200d78c
#define SaveWidgetPositionAndReset target_0200ee98
#define SetControlVisibility target_0200ea20
#define SetWidgetListVisibility target_020116a4
#define UpdateAnimationTimer target_0200d814
#define RestartControlAnimation target_0200f274
#define LoadTileResourceAt target_02008fac
#define PlaySoundEffect target_02005ba4
#define gScreens target_020c94f4
/* NAMES END */
#include "wwdiy/ship_screen.h"
typedef unsigned char u8;
/* data_0219f010: bytes 0xD3 and int 0xD8 are set here and cleared at the
 * conveyor's start and the end (meaning unknown; other screens clear 0xD3
 * when they leave). */
extern "C" {
extern SceneCallback gShipCallbacks[], gNoCallback;
extern u8 target_0219f010[];
void SetWidgetListVisibility(ShipList *, int), SaveWidgetPositionAndReset(ShipSprite *),
    SetControlVisibility(ShipSprite *, int), UpdateAnimationTimer(u8 *),
    StartWidgetMotion(u8 *, unsigned short, int, int, int, int, int),
    RestartControlAnimation(ShipWidget *, int), LoadTileResourceAt(BgLayer *, int, BgLayer *),
    PlaySoundEffect(u8 *, int);
}

/* SHIP_CB_FINALE_LIFT_DONE, the control's `done` after the lift: swaps sub
 * BG0 for BG2, hides finaleList but shows the second package (finale[7]
 * and [8]), resets finale[3] and [4], runs the timer through keyframes at
 * 0, 15, 30, 45 (flag 8) and 60, each advancing the tile frame
 * (SHIP_CB_TILE_FRAME), then SHIP_CB_FINALE_CONVEYOR; loads ShipFin0 on sub
 * BG2 and plays SHIP_SOUND_BOX. The volatile accesses keep the retail
 * load order. */
extern "C" void CloseShipFinaleBox(ShipScreen *ship, ShipList *control) {
  int i;
  ((volatile ScreenSettings *)gScreens)[SCREEN_SUB].layers =
      (((volatile ScreenSettings *)gScreens)[SCREEN_SUB].layers | SCREEN_LAYER_BG2) & ~SCREEN_LAYER_BG0;
  {
    int fn = ((volatile int *)&gNoCallback)[0],
        adj = ((volatile int *)&gNoCallback)[1];
    control->step.words[0] = fn;
    control->step.words[1] = adj;
  }
  {
    int fn = ((volatile int *)&gNoCallback)[0],
        adj = ((volatile int *)&gNoCallback)[1];
    control->done.words[0] = fn;
    control->done.words[1] = adj;
  }
  SetWidgetListVisibility(&ship->finaleList, 0);
  SaveWidgetPositionAndReset(&ship->finale[3]);
  SaveWidgetPositionAndReset(&ship->finale[4]);
  SetControlVisibility(&ship->finale[7], 1);
  SetControlVisibility(&ship->finale[8], 1);
  ship->animationStep = 0;
  u8 *track = ship->timer.motion;
  if (track) {
    UpdateAnimationTimer(track);
    StartWidgetMotion(track, 0, -1, 0, 0, 0, 0);
    for (i = 15; i < 60; i += 15)
      StartWidgetMotion(track, i, -1, 0, 0, 0, 8);
    StartWidgetMotion(track, 60, -1, 0, 0, 0, 0);
  } else
    RestartControlAnimation(&ship->timer, 60);
  SHIP_SET_CALLBACK(ship->timer.keyframe, SHIP_CB_TILE_FRAME);
  SHIP_SET_CALLBACK(ship->timer.done, SHIP_CB_FINALE_CONVEYOR);
  LoadTileResourceAt(&gSubBg2, 0, &ship->tilemaps[SHIP_TILEMAP_FIN0]);
  PlaySoundEffect(ship->base.sounds[0], SHIP_SOUND_BOX);
  *(int *)(target_0219f010 + 0xD8) = 63;
  target_0219f010[0xD3] = 1;
}
