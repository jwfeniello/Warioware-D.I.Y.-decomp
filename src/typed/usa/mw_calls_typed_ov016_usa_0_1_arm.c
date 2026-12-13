/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressShipLogoStyle ov016_021e10e0_usa_typed
#define PressShipLock ov016_021e1140_usa_typed
#define ActivateButtonAndPlaySound target_02037bd4
#define SelectShipLogoStyle target_021e37c4
#define SelectShipLock target_021e3aa0
/* NAMES END */
#include "wwdiy/ship_screen.h"

extern void ActivateButtonAndPlaySound();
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
    ActivateButtonAndPlaySound((int)ship, button, SHIP_KIND_AT_ADDRESS, ship->color == ship->logoColor, 0);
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
    ActivateButtonAndPlaySound((int)ship, button, SHIP_KIND_AT_ADDRESS, 0, 0);
  }
}
