#include "wwdiy/ship_screen.h"

extern SceneCallback gNoCallback;
extern SceneCallback gShipCallbacks[];
void SetControlVisibility(void *, int);
void StartMotionDelay(ShipSprite *, unsigned short);

/* SHIP_CB_TRUCK_ARRIVE, the `done` of the conveyor pair after the save
 * ended: hides the dropped package and the conveyor, shows truck[0] for 30
 * frames, then SHIP_CB_TRUCK_LOAD. */
void BringShipTruck(ShipScreen *ship, ShipSprite *pair) {
    pair->step = gNoCallback;
    pair->done = gNoCallback;
    SetControlVisibility(&ship->finale[1], 0);
    SetControlVisibility(&ship->finale[2], 0);
    SetControlVisibility(&ship->conveyorList, 0);
    ship->truck[0].imageF4 = 1;
    StartMotionDelay(&ship->truck[0], 30);
    SHIP_SET_CALLBACK(ship->truck[0].done, SHIP_CB_TRUCK_LOAD);
}
