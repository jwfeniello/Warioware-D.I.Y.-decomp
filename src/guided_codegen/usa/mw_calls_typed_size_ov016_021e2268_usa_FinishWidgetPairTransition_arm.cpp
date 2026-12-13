/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishShipTruck ov016_021e2268_usa_FinishWidgetPairTransition
#define gNoCallback target_020bfc00
#define ResetMenuSoundState target_02005f8c
#define gEditLock target_021a2c24
#define ShowControlWithParams target_02012198
#define StartWidgetPulseAnimation target_021e2cb0
#define RestartControlAnimation target_0200f274
#define MoveWidgetToAbsolutePosition target_0200efac
#define PlaySoundEffect target_02005ba4
/* NAMES END */
#include "wwdiy/ship_screen.h"
extern "C" {
extern SceneCallback gShipCallbacks[], gNoCallback;
extern int gEditLock;
extern unsigned char target_0219f010[];
extern unsigned char target_020ca010[];  /* the menu music (ResetMenuSoundState) */
void StartWidgetPulseAnimation(ShipScreen *, ShipSprite *), RestartControlAnimation(void *, int),
    MoveWidgetToAbsolutePosition(ShipList *, int, int, int, int), PlaySoundEffect(unsigned char *, int),
    ShowControlWithParams(SceneFade *, int, int, int, int), ResetMenuSoundState(unsigned char *, int);
}

/* SHIP_CB_TRUCK_GONE, the control's `done`: fades out; then a lesson
 * returns to the scene below (SHIP_CB_RETURN_LESSON), anything else shows
 * the shipped message (SHIP_CB_FINALE_END). Clears data_0219f010's two
 * fields and fades the menu music. */
extern "C" void FinishShipTruck(ShipScreen *ship, ShipList *control) {
  control->step = gNoCallback;
  control->done = gNoCallback;
  ShowControlWithParams(&ship->fade, SCENE_FADE_OUT, SHIP_FADE_FRAMES, 1, 1);
  if (gEditLock != SHIP_EDIT_LESSON) {
    SHIP_SET_CALLBACK(ship->fade.done, SHIP_CB_FINALE_END);
  } else {
    SHIP_SET_CALLBACK(ship->fade.done, SHIP_CB_RETURN_LESSON);
  }
  *(int *)(target_0219f010 + 0xd8) = 0;
  target_0219f010[0xd3] = 0;
  ResetMenuSoundState(target_020ca010, 16);
}
