#include "wwdiy/ship_screen.h"

extern int gShipKind;
int GetShipLogoAnimation(ShipScreen *);
unsigned int JumpObjectMotionToEnd(ShipSprite *);
void SetControlVisibility(ShipSprite *, int);
void MoveDisplayObjectToObject(ShipSprite *, ShipSprite *, unsigned short, int);

/* Selects logo style `style` (0-8; out of range hides the cursor): moves
 * the logo cursor to its button (jumping there when it was hidden) and
 * shows the logo preview (preview[4]) with the style. */
void SelectShipLogoStyle(ShipScreen *ship, int style) {
    extern void ShowButtonStateAndPlaySound(ShipScreen *, ShipSprite *, int, int, int);
    int animation;
    int shown;

    ship->logoStyle = style;
    if ((style >= 0) && (style < 9)) {
        if (MENU_CONTROL_BITS(&ship->logos[SHIP_LOGO_CURSOR])->visible != 0) {
            shown = 1;
        } else {
            shown = 0;
        }
        SetControlVisibility(&ship->logos[SHIP_LOGO_CURSOR], 1);
        MoveDisplayObjectToObject(&ship->logos[SHIP_LOGO_CURSOR], &ship->logos[ship->logoStyle], 8U, 4);
        if (shown == 0) {
            JumpObjectMotionToEnd(&ship->logos[SHIP_LOGO_CURSOR]);
        }
        animation = GetShipLogoAnimation(ship);
        ShowButtonStateAndPlaySound(ship, &ship->preview[4], gShipKind, animation, 0);
        return;
    }
    SetControlVisibility(&ship->logos[SHIP_LOGO_CURSOR], 0);
}
