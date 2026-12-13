/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallReleaseSceneResources_ov016 ov016_021def80_usa_m2c
#define ReleaseShipScreenResources target_021e0340
/* NAMES END */
#include "wwdiy/ship_screen.h"

void ReleaseShipScreenResources(ShipScreen *ship);

/* Virtual slot 12 of the ship screen (vtable data_ov016_021e5a5c): frees
 * what the setup loaded (ReleaseShipScreenResources). */
void CallReleaseSceneResources_ov016(ShipScreen *ship) {
    ReleaseShipScreenResources(ship);
}
