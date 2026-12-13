/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BringShipTruck ov016_021e2094_usa_point_update
#define SetControlVisibility target_0200ea20
#define gNoCallback target_020bfc00
#define RestartControlAnimation target_0200f274
/* NAMES END */
#include "wwdiy/ship_screen.h"

extern SceneCallback gNoCallback;
extern SceneCallback gShipCallbacks[];
void SetControlVisibility(void *, int);
void RestartControlAnimation(ShipSprite *, unsigned short);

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
    RestartControlAnimation(&ship->truck[0], 30);
    SHIP_SET_CALLBACK(ship->truck[0].done, SHIP_CB_TRUCK_LOAD);
}
