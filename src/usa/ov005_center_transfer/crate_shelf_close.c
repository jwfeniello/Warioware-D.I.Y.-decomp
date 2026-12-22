#include "wwdiy/center.h"
#include "wwdiy/decls/ov005_center_transfer.h"
void ShowWfcMenuAfterCrate();
void ReturnToCrateOwnerPage();
void IsWithinLastWeek();
void PressShelfBack();
extern CenterWork *gCenterWork;

/* After "You shipped the product!": closes the shelf, back to the crate. */
void CloseShelfAfterCrateShip(CenterScene *scene) {
    PressShelfBack(scene, 0);
}

/* Is the NinSoft Store closed? When the server says so, or when no list has
 * any games. */
int IsStoreClosed(void) {
    if (gCenterWork->store.closed != 0) {
        return 1;
    }
    if ((gCenterWork->store.weeklyCount == 0) && (gCenterWork->store.bigNameCount == 0) &&
        (gCenterWork->store.themeCount == 0)) {
        return 1;
    }
    return 0;
}

/* The shelf for shipping to a crate, left for the choice of the owner. */
void ReturnToCrateOwnerFromShelf(void) {
    ReturnToCrateOwnerPage();
}

/* Shipping failed: closes the shelf, back to the crate. */
void CloseShelfAfterCrateError(CenterScene *scene) {
    PressShelfBack(scene, 0);
}

/* Is the date "yyyy-mm-dd" at `text` within the last week? (Declared void,
 * but the result of IsWithinLastWeek is returned.) */
void IsDateTextWithinLastWeek(CenterScene *scene, char *text) {
    int year;
    int month;
    int day;

    year = 0;
    month = 0;
    day = 0;
    ParseDateText(&year, &month, &day, text);
    IsWithinLastWeek(scene, year, month, day);
}

/* The shelf for shipping to a crate, left for the menu offline. */
void ShowWfcMenuAfterCrateShelf(void) {
    ShowWfcMenuAfterCrate();
}
