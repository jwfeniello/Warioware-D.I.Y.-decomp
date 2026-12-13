/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EnterShipScreenState ov016_021e2f24_usa_value_layout
#define SeekControlAnimationToEnd target_0200e360
#define StartShipIntro target_021e296c
#define StartShippingAnimation target_021e2abc
#define SelectShipColor target_021e3268
#define SelectShipShape target_021e3358
#define SelectShipLogoColor target_021e3684
#define SelectShipLogoStyle target_021e37c4
#define OpenShipDescriptionPage target_021e3dec
#define SetShipPageWindow target_021e4064
/* NAMES END */
#include "wwdiy/ship_screen.h"

extern int gShipPlaced;
unsigned int SeekControlAnimationToEnd(void *);
void StartShipIntro(ShipScreen *);
void StartShippingAnimation(ShipScreen *);
void SelectShipColor(ShipScreen *, int);
void SelectShipShape(ShipScreen *, int);
void SelectShipLogoColor(ShipScreen *, int);
void SelectShipLogoStyle(ShipScreen *, int);
void OpenShipDescriptionPage(ShipScreen *);
void SetShipPageWindow(ShipScreen *, unsigned int);

/* Puts the screen in its first state after the setup. Before the shop
 * (gShipPlaced 0): the intro when `intro` is set (the start), otherwise
 * (back from the shop) the description page with every choice shown. After
 * the shop placed the creation: the shipping animation. */
void EnterShipScreenState(ShipScreen *ship, unsigned char intro) {
    int i;

    switch (gShipPlaced) {
    case 0:
        if (intro != 0) {
            StartShipIntro(ship);
            return;
        }
        ship->page = SHIP_PAGE_DESCRIPTION;
        SetShipPageWindow(ship, ship->page);
        SelectShipColor(ship, ship->color);
        SelectShipShape(ship, ship->shape);
        SelectShipLogoColor(ship, ship->logoColor);
        SelectShipLogoStyle(ship, ship->logoStyle);
        OpenShipDescriptionPage(ship);
        i = 0;
        do {
            SeekControlAnimationToEnd(&ship->navButtons[i]);
            i += 1;
        } while (i < SHIP_NAV_BUTTONS);
        SeekControlAnimationToEnd(&ship->base.widgets[0]);
        return;
    case 1:
        ship->page = SHIP_PAGE_SHIPPING;
        StartShippingAnimation(ship);
        return;
    }
}
