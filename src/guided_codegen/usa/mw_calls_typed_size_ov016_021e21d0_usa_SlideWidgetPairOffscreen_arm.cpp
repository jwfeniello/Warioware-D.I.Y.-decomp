/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DriveShipTruck ov016_021e21d0_usa_SlideWidgetPairOffscreen
#define gNoCallback target_020bfc00
#define ResetMenuSoundState target_02005f8c
#define RestartControlAnimation target_0200f274
#define MoveWidgetToAbsolutePosition target_0200efac
#define PlaySoundEffect target_02005ba4
#define gEditLock target_021a2c24
#define StartWidgetPulseAnimation target_021e2cb0
#define ShowControlWithParams target_02012198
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

/* SHIP_CB_TRUCK_DRIVE, truckList's `done`: moves the truck to x -256 (off
 * the screen) in 30 frames with SHIP_SOUND_TRUCK; 60 frames later the
 * control's `done` is SHIP_CB_TRUCK_GONE. */
extern "C" void DriveShipTruck(ShipScreen *ship, ShipList *list) {
  list->step = gNoCallback;
  list->done = gNoCallback;
  MoveWidgetToAbsolutePosition(&ship->truckList, -256, 0, 30, 2);
  RestartControlAnimation(&ship->base.control, 60);
  SHIP_SET_CALLBACK(ship->base.control.done, SHIP_CB_TRUCK_GONE);
  PlaySoundEffect(ship->base.sounds[0], SHIP_SOUND_TRUCK);
}
