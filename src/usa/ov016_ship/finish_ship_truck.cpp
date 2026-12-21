#include "wwdiy/ship_screen.h"
extern "C" {
extern SceneCallback gShipCallbacks[], gNoCallback;
extern int gEditLock;
extern unsigned char target_0219f010[];
extern unsigned char gSound[];  /* the menu music (StopMusic) */
void ShakeShipTruckPart(ShipScreen *, ShipSprite *), StartMotionDelay(void *, int),
    MoveDisplayObjectBy(ShipList *, int, int, int, int), PlaySoundEffect(unsigned char *, int),
    StartDisplayFade(SceneFade *, int, int, int, int), StopMusic(unsigned char *, int);
}

/* SHIP_CB_TRUCK_GONE, the control's `done`: fades out; then a lesson
 * returns to the scene below (SHIP_CB_RETURN_LESSON), anything else shows
 * the shipped message (SHIP_CB_FINALE_END). Clears data_0219f010's two
 * fields and fades the menu music. */
extern "C" void FinishShipTruck(ShipScreen *ship, ShipList *control) {
  control->step = gNoCallback;
  control->done = gNoCallback;
  StartDisplayFade(&ship->fade, SCENE_FADE_OUT, SHIP_FADE_FRAMES, 1, 1);
  if (gEditLock != SHIP_EDIT_LESSON) {
    SHIP_SET_CALLBACK(ship->fade.done, SHIP_CB_FINALE_END);
  } else {
    SHIP_SET_CALLBACK(ship->fade.done, SHIP_CB_RETURN_LESSON);
  }
  *(int *)(target_0219f010 + 0xd8) = 0;
  target_0219f010[0xd3] = 0;
  StopMusic(gSound, 16);
}
