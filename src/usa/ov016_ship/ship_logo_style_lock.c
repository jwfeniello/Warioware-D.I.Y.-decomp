#include "wwdiy/ship_screen.h"

extern void ShowButtonStateAndPlaySound();
extern void SelectShipLogoStyle();
extern void SelectShipLock();
/* gShipKind read through its absolute address, as the matched source does:
 * the build has no relocation for it here, so the symbol can't be used. */
#define SHIP_KIND_AT_ADDRESS (*(unsigned int *)0x21a2c90u)

/* Press handler of a logo style: selects style `button->id` unless it is
 * already selected, and shows the button pressed (animation 1 when the
 * logo has the package's colour). */
void PressShipLogoStyle(ShipScreen *ship, ShipSprite *button)
{
  int choice;

  choice = button->id;
  if ( ship->logoStyle != choice )
  {
    SelectShipLogoStyle(ship, choice);
    ShowButtonStateAndPlaySound((int)ship, button, SHIP_KIND_AT_ADDRESS, ship->color == ship->logoColor, 0);
  }
}

/* Press handler of an import setting: selects setting `button->id` unless
 * it is already selected. */
void PressShipLock(ShipScreen *ship, ShipSprite *button)
{
  int choice;

  choice = button->id;
  if ( ship->lock != choice )
  {
    SelectShipLock(ship, choice);
    ShowButtonStateAndPlaySound((int)ship, button, SHIP_KIND_AT_ADDRESS, 0, 0);
  }
}
