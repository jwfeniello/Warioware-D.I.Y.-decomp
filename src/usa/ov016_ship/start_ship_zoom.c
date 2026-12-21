#include "wwdiy/ship_screen.h"

void ApplyShipZoom(ShipScreen *ship);

/* Starts a zoom from `start` to `target` (20.12 scale): the step is an
 * eighth of the distance (SHIP_ZOOM_FRAMES), and the scale is applied at
 * once. */
void StartShipZoom(ShipScreen *ship, int target, int start) {
    int distance;

    ship->zoomTarget = target;
    ship->zoom = start;
    distance = ship->zoomTarget - start;
    ship->zoomStep = distance / SHIP_ZOOM_FRAMES;
    ApplyShipZoom(ship);
}
