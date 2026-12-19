/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CloseShelfAfterCrateShip ov005_021ef5bc_usa_m2c
#define IsStoreClosed ov005_021efa54_usa_m2c
#define ReturnToCrateOwnerFromShelf ov005_021eef8c_usa_m2c
#define CloseShelfAfterCrateError ov005_021ef5cc_usa_m2c
#define IsDateTextWithinLastWeek ov005_021efae8_usa_m2c
#define ShowWfcMenuAfterCrateShelf ov005_021eef80_usa_m2c
#define IsWithinLastWeek target_021efa98
#define PressShelfBack target_021f9f98
#define ParseDateText target_021de888
#define ShowWfcMenuAfterCrate target_021ee34c
#define ReturnToCrateOwnerPage target_021ee398
/* NAMES END */
#include "wwdiy/center.h"
void ParseDateText();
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
