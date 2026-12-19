/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StopExchangeAfterStocking ov005_021e8480_usa_context
#define ConfirmWiiMenu ov005_021e8714_usa_context
#define StopExchange target_021e61b4
#define OpenWiiShipShelf target_021e8818
#define WaitForWiiProduct target_021e8938
/* NAMES END */
#include "wwdiy/center_calls.h"
 StopExchange();
 OpenWiiShipShelf();
 WaitForWiiProduct();

/* Link guard while the result of stocking is sent. */
void StopExchangeAfterStocking(CenterScene *scene) {
    scene->shelfActive = 1;
    StopExchange(scene);
}

/* "OK" in the Wii menu. */
void ConfirmWiiMenu(CenterScene *scene) {
    int choice;

    choice = scene->wiiChoice;
    switch (choice) {
    case CENTER_WII_SHIP:
        OpenWiiShipShelf(scene);
        return;
    case CENTER_WII_RECEIVE:
        WaitForWiiProduct(scene);
        return;
    }
}
