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

/* SHIP_CB_TRUCK_DRIVE, truckList's `done`: moves the truck to x -256 (off
 * the screen) in 30 frames with SHIP_SOUND_TRUCK; 60 frames later the
 * control's `done` is SHIP_CB_TRUCK_GONE. */
extern "C" void DriveShipTruck(ShipScreen *ship, ShipList *list) {
  list->step = gNoCallback;
  list->done = gNoCallback;
  MoveDisplayObjectBy(&ship->truckList, -256, 0, 30, 2);
  StartMotionDelay(&ship->base.control, 60);
  SHIP_SET_CALLBACK(ship->base.control.done, SHIP_CB_TRUCK_GONE);
  PlaySoundEffect(ship->base.sounds[0], SHIP_SOUND_TRUCK);
}
