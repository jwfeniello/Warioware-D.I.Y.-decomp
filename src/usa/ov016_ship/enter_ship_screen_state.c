#include "wwdiy/ship_screen.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_graphics.h"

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
            JumpObjectMotionToEnd(&ship->navButtons[i]);
            i += 1;
        } while (i < SHIP_NAV_BUTTONS);
        JumpObjectMotionToEnd(&ship->base.widgets[0]);
        return;
    case 1:
        ship->page = SHIP_PAGE_SHIPPING;
        StartShippingAnimation(ship);
        return;
    }
}
