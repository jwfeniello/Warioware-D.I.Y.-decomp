/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReportWiiStockingStep ov005_021e9054_usa_m2c
#define ReturnAfterWiiLoss ov005_021e9720_usa_m2c
#define ReturnToWiiMenuStep ov005_021e987c_usa_m2c
#define ShipToWiiStep ov005_021e9a20_usa_m2c
#define LeaveWiiStockingShelf ov005_021e9310_usa_m2c
#define CloseWiiShipShelf target_021e988c
#define ReportWiiStocking target_021e9060
#define ShipToWii target_021e9a2c
#define PressShelfBack target_021f9f98
/* NAMES END */
#include "wwdiy/center_calls.h"
 ReportWiiStocking();
 CloseWiiShipShelf();
 ShipToWii();
 PressShelfBack();

/* Callbacks that only pass on to another routine. */

/* The Wii's product is stocked. */
void ReportWiiStockingStep(void) {
    ReportWiiStocking();
}

/* Scene steps while the shipping shelf closes: after a lost connection, and
 * after "Back". */
void ReturnAfterWiiLoss(CenterScene *scene) {
    CloseWiiShipShelf(scene, 1);
}

/* The same after "Back". */
void ReturnToWiiMenuStep(CenterScene *scene) {
    CloseWiiShipShelf(scene, 0);
}

/* "Send {11}?" to the Wii answered yes. */
void ShipToWiiStep(void) {
    ShipToWii();
}

/* The window of the stocking report has closed: closes the shelf, then
 * ReturnToWiiMenu. */
void LeaveWiiStockingShelf(CenterScene *scene) {
    PressShelfBack(scene, 0);
}
