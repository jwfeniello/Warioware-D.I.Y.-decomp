/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishShipSaving ov016_021e2948_usa_m2c_sweep_sp2p4_byte
#define SetControlVisibility target_0200ea20
/* NAMES END */
#include "wwdiy/ship_screen.h"

void SetControlVisibility(void *, int);

/* SHIP_CB_SAVED, the saving window's `done`: the creation is saved, so the
 * conveyor may finish (saveDone), and savedList is hidden. */
void FinishShipSaving(ShipScreen *ship) {
    ship->saveDone = 1;
    SetControlVisibility(&ship->savedList, 0);
}
