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
