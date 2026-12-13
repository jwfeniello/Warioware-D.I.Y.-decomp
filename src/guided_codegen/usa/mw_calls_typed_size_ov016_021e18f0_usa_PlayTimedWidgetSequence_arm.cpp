/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LiftShipFinaleBox ov016_021e18f0_usa_PlayTimedWidgetSequence
#define StartWidgetMotionDefault target_0200d75c
#define gNoCallback target_020bfc00
#define PushAnimationKeyframe target_0200d7bc
#define gScreens target_020c94f4
#define UpdateAnimationTimer target_0200d814
#define UpdateWidgetAbsoluteYAnimation target_021e1868
#define RestartControlAnimation target_0200f274
#define GetArrayElement16 target_02088374
#define SumAnimFrameDurations target_0204f2b4
/* NAMES END */
#include "wwdiy/ship_screen.h"
typedef unsigned char u8;
typedef unsigned short u16;
extern "C" {
extern SceneCallback gNoCallback, gShipCallbacks[];
void UpdateWidgetAbsoluteYAnimation(ShipScreen *, ShipList *), UpdateAnimationTimer(u8 *),
    StartWidgetMotionDefault(u8 *, u16, int, int, int, int),
    PushAnimationKeyframe(u8 *, u16, int, int, int, int, int, int),
    RestartControlAnimation(SceneList *, u16);
void *GetArrayElement16(void *, u16);
int SumAnimFrameDurations(void *);
}

/* SHIP_CB_FINALE_LIFT, finaleList's `done` when it stopped: scrolls the
 * screens to it a last time, turns on sub BG0 and main BG0/BG2, clears the
 * list's step and done, and plays finale[6]'s animation (its length from
 * its layout row). finale[3] gets keyframes at 20, 46, 72 and the end with
 * values 245-248 (probably sound effects), then rises 16 pixels; finale[4]
 * waits and moves 16 down. SHIP_CB_FINALE_LIFT_DONE follows 40 frames
 * after the animation. The volatile reads keep the retail load order. */
extern "C" void LiftShipFinaleBox(ShipScreen *ship, ShipList *list) {
  UpdateWidgetAbsoluteYAnimation(ship, list);
  gScreens[SCREEN_SUB].layers = gScreens[SCREEN_SUB].layers | SCREEN_LAYER_BG0;
  gScreens[SCREEN_MAIN].layers =
      ((volatile ScreenSettings *)gScreens)[SCREEN_MAIN].layers | (SCREEN_LAYER_BG0 | SCREEN_LAYER_BG2);
  {
    int fn = ((volatile int *)&gNoCallback)[0],
        adjustment = ((volatile int *)&gNoCallback)[1];
    list->step.words[0] = fn;
    list->step.words[1] = adjustment;
  }
  {
    int fn = ((volatile int *)&gNoCallback)[0],
        adjustment = ((volatile int *)&gNoCallback)[1];
    list->done.words[0] = fn;
    list->done.words[1] = adjustment;
  }
  ship->finale[6].imageF4 = 1;
  u16 duration = 0;
  u8 *clip = (u8 *)ship->finale[6].layout;
  if (clip)
    duration = SumAnimFrameDurations(
        GetArrayElement16((void *)ship->sprites[0].characters, *(u16 *)(clip + 8)));
  UpdateAnimationTimer(ship->finale[3].motion);
  StartWidgetMotionDefault(ship->finale[3].motion, 0, -1, 0, 0, 0);
  PushAnimationKeyframe(ship->finale[3].motion, 20, -1, 0, 0, 0, 1, 245);
  PushAnimationKeyframe(ship->finale[3].motion, 46, -1, 0, 0, 0, 1, 246);
  PushAnimationKeyframe(ship->finale[3].motion, 72, -1, 0, 0, 0, 1, 247);
  PushAnimationKeyframe(ship->finale[3].motion, duration, -1, 0, 0, 1, 1, 248);
  StartWidgetMotionDefault(ship->finale[3].motion, duration + 10, -1, 0, -16, 1);
  UpdateAnimationTimer(ship->finale[4].motion);
  StartWidgetMotionDefault(ship->finale[4].motion, 0, -1, 0, 0, 0);
  StartWidgetMotionDefault(ship->finale[4].motion, duration, -1, 0, 0, 1);
  StartWidgetMotionDefault(ship->finale[4].motion, duration + 10, -1, 0, 16, 1);
  RestartControlAnimation(&ship->base.control, duration + 40);
  SHIP_SET_CALLBACK(ship->base.control.done, SHIP_CB_FINALE_LIFT_DONE);
}
