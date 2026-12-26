#include "wwdiy/ship_screen.h"

void ReleaseShipScreenResources(ShipScreen *ship);

/* Virtual slot 12 of the ship screen (vtable vtable_CShip_021e5a5c): frees
 * what the setup loaded (ReleaseShipScreenResources). */
void CallReleaseShipScreenResources(ShipScreen *ship) {
    ReleaseShipScreenResources(ship);
}
