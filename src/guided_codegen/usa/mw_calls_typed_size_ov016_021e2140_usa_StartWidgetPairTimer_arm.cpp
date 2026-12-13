/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadShipTruck ov016_021e2140_usa_StartWidgetPairTimer
#define StartWidgetPulseAnimation target_021e2cb0
#define gNoCallback target_020bfc00
#define ResetMenuSoundState target_02005f8c
#define RestartControlAnimation target_0200f274
#define gEditLock target_021a2c24
#define MoveWidgetToAbsolutePosition target_0200efac
#define PlaySoundEffect target_02005ba4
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

/* SHIP_CB_TRUCK_LOAD, truck[0]'s `done`: starts the pulse animation of
 * both truck sprites (StartWidgetPulseAnimation) and after 30 frames of
 * truckList SHIP_CB_TRUCK_DRIVE. */
extern "C" void LoadShipTruck(ShipScreen *ship, ShipSprite *truck) {
  truck->step = gNoCallback;
  truck->done = gNoCallback;
  StartWidgetPulseAnimation(ship, &ship->truck[1]);
  StartWidgetPulseAnimation(ship, &ship->truck[0]);
  RestartControlAnimation(&ship->truckList, 30);
  SHIP_SET_CALLBACK(ship->truckList.done, SHIP_CB_TRUCK_DRIVE);
}
