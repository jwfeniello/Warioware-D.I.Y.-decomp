/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ZoomInToCase ov016_021e1188_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ZoomOutFromCase ov016_021e11b4_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gScreens target_020c94f4
#define gNoCallback target_020bfc00
#define StartShipZoom target_021e3fac
#define SetControlVisibility target_0200ea20
/* NAMES END */
#include "wwdiy/ship_screen.h"

extern SceneCallback gNoCallback;
void SetControlVisibility(void *, int);
void StartShipZoom(ShipScreen *, int target, int start);

/* SHIP_CB_ZOOM_IN, the `done` of previewList after it slid away on the way
 * to the description page: zooms from 1.0 to 2.0. */
void ZoomInToCase(ShipScreen *ship, ShipList *list) {
    list->done = gNoCallback;
    StartShipZoom(ship, SHIP_ZOOM_CASE, SHIP_ZOOM_NORMAL);
}

/* SHIP_CB_ZOOM_OUT, the `done` of the package case after it faded out
 * (back from the description page): hides the case, shows sub BG3 instead
 * of BG0/BG2 with BG2's scroll reset, and zooms from 2.0 back to 1.0. */
void ZoomOutFromCase(ShipScreen *ship) {
    SetControlVisibility(&ship->packageCase, 0);
    ship->packageCase.done = gNoCallback;
    gScreens[SCREEN_SUB].layers = (gScreens[SCREEN_SUB].layers & ~(SCREEN_LAYER_BG0 | SCREEN_LAYER_BG2)) | SCREEN_LAYER_BG3;
    gScreens[SCREEN_SUB].bgScroll[2][0] = 0;
    gScreens[SCREEN_SUB].bgScroll[2][1] = 0;
    StartShipZoom(ship, SHIP_ZOOM_NORMAL, SHIP_ZOOM_CASE);
}
