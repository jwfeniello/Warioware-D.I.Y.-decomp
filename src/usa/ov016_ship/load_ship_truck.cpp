#include "wwdiy/ship_screen.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_system.h"
extern "C" {
extern SceneCallback gShipCallbacks[], gNoCallback;
extern unsigned char target_0219f010[];
extern unsigned char gSound[];  /* the menu music (StopMusic) */
void ShakeShipTruckPart(ShipScreen *, ShipSprite *);
}

/* SHIP_CB_TRUCK_LOAD, truck[0]'s `done`: starts the pulse animation of
 * both truck sprites (ShakeShipTruckPart) and after 30 frames of
 * truckList SHIP_CB_TRUCK_DRIVE. */
extern "C" void LoadShipTruck(ShipScreen *ship, ShipSprite *truck) {
  truck->step = gNoCallback;
  truck->done = gNoCallback;
  ShakeShipTruckPart(ship, &ship->truck[1]);
  ShakeShipTruckPart(ship, &ship->truck[0]);
  StartMotionDelay(&ship->truckList, 30);
  SHIP_SET_CALLBACK(ship->truckList.done, SHIP_CB_TRUCK_DRIVE);
}
