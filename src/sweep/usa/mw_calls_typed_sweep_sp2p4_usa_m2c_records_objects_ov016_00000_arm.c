/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EnterPreviousShipPage ov016_021e0ed0_usa_m2c_records_objects_sweep_sp2p4_both
#define EnterNextShipPage ov016_021e0f70_usa_m2c_records_objects_sweep_sp2p4_both
#define SeekControlAnimationToEnd target_0200e360
#define SetControlVisibility target_0200ea20
#define gNoCallback target_020bfc00
#define OpenScenePaletteScreen target_021e3470
#define SetAnimationActive target_0200ee2c
#define OpenRecordSelectionScreen target_021e2ffc
#define OpenShipLockPage target_021e390c
/* NAMES END */
#include "wwdiy/ship_screen.h"

extern SceneCallback gNoCallback;
unsigned int SeekControlAnimationToEnd(ShipSprite *);
void SetControlVisibility(ShipSprite *, int);
void SetAnimationActive(ShipSprite *, int);
void OpenRecordSelectionScreen(ShipScreen *);
void OpenScenePaletteScreen(ShipScreen *);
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
        OpenRecordSelectionScreen(ship);
        SeekControlAnimationToEnd(&ship->navButtons[SHIP_NAV_BACK]);
        SetControlVisibility(&ship->navButtons[SHIP_NAV_BACK], 0);
        break;
    case SHIP_PAGE_LOGO:
        OpenScenePaletteScreen(ship);
        SeekControlAnimationToEnd(&ship->navButtons[SHIP_NAV_BACK]);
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
        OpenScenePaletteScreen(ship);
        SeekControlAnimationToEnd(&ship->navButtons[SHIP_NAV_QUIT]);
        SetAnimationActive(&ship->navButtons[SHIP_NAV_BACK], 1);
        SetControlVisibility(&ship->navButtons[SHIP_NAV_BACK], 1);
        break;
    case SHIP_PAGE_LOCK:
        OpenShipLockPage(ship);
        SeekControlAnimationToEnd(&ship->navButtons[SHIP_NAV_BACK]);
        SetControlVisibility(&ship->navButtons[SHIP_NAV_BACK], 1);
        break;
    }
    ship->page = ship->nextPage;
    control->done = gNoCallback;
}
