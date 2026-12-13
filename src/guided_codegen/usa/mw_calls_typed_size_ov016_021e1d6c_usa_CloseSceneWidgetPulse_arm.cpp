/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartShipConveyor ov016_021e1d6c_usa_CloseSceneWidgetPulse
#define gNoCallback target_020bfc00
#define SetControlVisibility target_0200ea20
#define StartWidgetMotion target_0200d78c
#define RestartControlAnimation target_0200f274
#define DropShipSprite target_021e2d30
#define SetWidgetListVisibility target_020116a4
#define UpdateAnimationTimer target_0200d814
#define PlaySoundEffect target_02005ba4
#define DropNextShipPair target_021e1f44
#define gScreens target_020c94f4
/* NAMES END */
#include "wwdiy/ship_screen.h"
typedef unsigned char u8;
extern "C" {
extern SceneCallback gShipCallbacks[], gNoCallback;
extern u8 target_0219f010[];
void SetWidgetListVisibility(ShipList *, int), SetControlVisibility(void *, int),
    UpdateAnimationTimer(u8 *), StartWidgetMotion(u8 *, unsigned short, int, int, int, int, int),
    RestartControlAnimation(void *, int), PlaySoundEffect(u8 *, int);
}
extern "C" {
void DropShipSprite(ShipScreen *, ShipSprite *), DropNextShipPair(ShipScreen *, ShipList *);
}

/* SHIP_CB_FINALE_CONVEYOR, the timer's `done`: swaps sub BG2 back for BG0,
 * shows finaleList without the second package, lets the package (finale[1]
 * and [2], priority cleared) drop away, and starts the conveyor: the first
 * pair drops in, and each keyframe of conveyorList (frame 0, then 8 with
 * flag 9, repeating: motion flag bit 1) shows the next pair
 * (SHIP_CB_NEXT_PAIR). After 60 frames the control's `done`
 * (SHIP_CB_CONVEYOR_RUNNING) waits for the save. Plays SHIP_SOUND_CONVEYOR.
 * The volatile accesses keep the retail load order. */
extern "C" void StartShipConveyor(ShipScreen *ship, ShipWidget *timer) {
  ((volatile ScreenSettings *)gScreens)[SCREEN_SUB].layers =
      (((volatile ScreenSettings *)gScreens)[SCREEN_SUB].layers | SCREEN_LAYER_BG0) & ~SCREEN_LAYER_BG2;
  {
    int fn = ((volatile int *)&gNoCallback)[0],
        adj = ((volatile int *)&gNoCallback)[1];
    timer->step.words[0] = fn;
    timer->step.words[1] = adj;
  }
  {
    int fn = ((volatile int *)&gNoCallback)[0],
        adj = ((volatile int *)&gNoCallback)[1];
    timer->done.words[0] = fn;
    timer->done.words[1] = adj;
  }
  SetWidgetListVisibility(&ship->finaleList, 1);
  SetControlVisibility(&ship->finale[7], 0);
  SetControlVisibility(&ship->finale[8], 0);
  ship->finale[1].attributes &= ~SCENE_SPRITE_PRIORITY_MASK;
  ship->finale[2].attributes &= ~SCENE_SPRITE_PRIORITY_MASK;
  DropShipSprite(ship, &ship->finale[1]);
  DropShipSprite(ship, &ship->finale[2]);
  ship->animationStep = 0;
  DropNextShipPair(ship, &ship->conveyorList);
  SetControlVisibility(&ship->conveyorList, 1);
  u8 *track = ship->conveyorList.motion;
  if (track) {
    UpdateAnimationTimer(track);
    StartWidgetMotion(track, 0, -1, 0, 0, 0, 1);
    StartWidgetMotion(track, 8, -1, 0, 0, 0, 9);
    track[8] |= 2;
  } else
    RestartControlAnimation(&ship->conveyorList, 60);
  SHIP_SET_CALLBACK(ship->conveyorList.keyframe, SHIP_CB_NEXT_PAIR);
  RestartControlAnimation(&ship->base.control, 60);
  SHIP_SET_CALLBACK(ship->base.control.done, SHIP_CB_CONVEYOR_RUNNING);
  PlaySoundEffect(ship->base.sounds[0], SHIP_SOUND_CONVEYOR);
  *(int *)(target_0219f010 + 0xD8) = 0;
  target_0219f010[0xD3] = 0;
}
