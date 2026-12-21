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
