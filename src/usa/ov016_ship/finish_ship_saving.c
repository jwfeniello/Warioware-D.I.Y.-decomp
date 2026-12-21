#include "wwdiy/ship_screen.h"

void SetControlVisibility(void *, int);

/* SHIP_CB_SAVED, the saving window's `done`: the creation is saved, so the
 * conveyor may finish (saveDone), and savedList is hidden. */
void FinishShipSaving(ShipScreen *ship) {
    ship->saveDone = 1;
    SetControlVisibility(&ship->savedList, 0);
}
