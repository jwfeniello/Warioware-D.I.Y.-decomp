#include "wwdiy/ship_screen.h"

extern SceneCallback gNoCallback;
unsigned int JumpObjectMotionToEnd(ShipSprite *);
void SetControlVisibility(ShipSprite *, int);
void SetMotionReverse(ShipSprite *, int);
void OpenShipPackagePage(ShipScreen *);
void OpenShipLogoPage(ShipScreen *);
void OpenShipLockPage(ShipScreen *);

/* SHIP_CB_BACK_TO_PACKAGE and SHIP_CB_BACK_TO_LOGO, the control's `done`
 * after the back button: unlocks the screen and opens nextPage (the
 * package page hides the back button), then makes it the page. */
void EnterPreviousShipPage(ShipScreen *ship, ShipList *control) {
    unsigned int page;

    ship->base.control.flags &= ~SCENE_CONTROL_LOCKED;
    page = ship->nextPage;
    switch (page) {
    case SHIP_PAGE_PACKAGE:
        OpenShipPackagePage(ship);
        JumpObjectMotionToEnd(&ship->navButtons[SHIP_NAV_BACK]);
        SetControlVisibility(&ship->navButtons[SHIP_NAV_BACK], 0);
        break;
    case SHIP_PAGE_LOGO:
        OpenShipLogoPage(ship);
        JumpObjectMotionToEnd(&ship->navButtons[SHIP_NAV_BACK]);
        SetControlVisibility(&ship->navButtons[SHIP_NAV_BACK], 1);
        break;
    }
    ship->page = ship->nextPage;
    control->done = gNoCallback;
}

/* SHIP_CB_NEXT_TO_LOGO and SHIP_CB_NEXT_TO_LOCK, the control's `done`
 * after the next button: unlocks the screen and opens nextPage with the
 * back button shown and enabled, then makes it the page. */
void EnterNextShipPage(ShipScreen *ship, ShipList *control) {
    unsigned int page;

    ship->base.control.flags &= ~SCENE_CONTROL_LOCKED;
    page = ship->nextPage;
    switch (page) {
    case SHIP_PAGE_LOGO:
        OpenShipLogoPage(ship);
        JumpObjectMotionToEnd(&ship->navButtons[SHIP_NAV_QUIT]);
        SetMotionReverse(&ship->navButtons[SHIP_NAV_BACK], 1);
        SetControlVisibility(&ship->navButtons[SHIP_NAV_BACK], 1);
        break;
    case SHIP_PAGE_LOCK:
        OpenShipLockPage(ship);
        JumpObjectMotionToEnd(&ship->navButtons[SHIP_NAV_BACK]);
        SetControlVisibility(&ship->navButtons[SHIP_NAV_BACK], 1);
        break;
    }
    ship->page = ship->nextPage;
    control->done = gNoCallback;
}
