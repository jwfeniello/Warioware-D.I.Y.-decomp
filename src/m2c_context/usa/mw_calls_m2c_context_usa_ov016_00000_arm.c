/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressShipLogoColor ov016_021e10a0_usa_context
#define PressShipShape ov016_021e1060_usa_context
#define PressShipColor ov016_021e1020_usa_context
#define UpdateWidgetAbsoluteYAnimation ov016_021e1868_usa_context
#define gScreens target_020c94f4
#define ActivateButtonAndPlaySound target_02037bd4
#define GetAbsoluteY target_0200eeec
#define SelectShipColor target_021e3268
#define SelectShipShape target_021e3358
#define SelectShipLogoColor target_021e3684
/* NAMES END */
#include "wwdiy/ship_screen.h"

/* ActivateButtonAndPlaySound (0x02037bd4) sets the sprite's animation
 * (set, index) and plays the animation's sound plus the last argument. */
void ActivateButtonAndPlaySound(ShipScreen *, ShipSprite *, int set, int animation, int soundOffset);
void SelectShipColor(ShipScreen *, int);
void SelectShipShape(ShipScreen *, int);
void SelectShipLogoColor(ShipScreen *, int);
int GetAbsoluteY(void *);

/* Press handler of a logo colour (the colour row on the logo page): selects
 * colour `button->id` unless it is already selected, and shows the button
 * pressed. */
void PressShipLogoColor(ShipScreen *ship, ShipSprite *button) {
    unsigned char choice;

    choice = button->id;
    if (ship->logoColor == choice) {
        return;
    }
    SelectShipLogoColor(ship, choice);
    ActivateButtonAndPlaySound(ship, button, 0, 0, 0);
}

/* Press handler of a package shape: selects shape `button->id` unless it
 * is already selected. */
void PressShipShape(ShipScreen *ship, ShipSprite *button) {
    unsigned char choice;

    choice = button->id;
    if (ship->shape == choice) {
        return;
    }
    SelectShipShape(ship, choice);
    ActivateButtonAndPlaySound(ship, button, 0, 0, 0);
}

/* Press handler of a package colour: selects colour `button->id` unless it
 * is already selected. */
void PressShipColor(ShipScreen *ship, ShipSprite *button) {
    unsigned char choice;

    choice = button->id;
    if (ship->color == choice) {
        return;
    }
    SelectShipColor(ship, choice);
    ActivateButtonAndPlaySound(ship, button, 0, 0, 0);
}

/* Step of finaleList in the shipping animation (SHIP_CB_FINALE_SCROLL):
 * turns on sub BG0 and main BG0/BG3 and scrolls them with the list, so the
 * screens follow it as it moves (192 = one screen height). */
void UpdateWidgetAbsoluteYAnimation(ShipScreen *ship, ShipList *list) {
    gScreens[SCREEN_SUB].layers = gScreens[SCREEN_SUB].layers | SCREEN_LAYER_BG0;
    gScreens[SCREEN_SUB].bgScroll[0][0] = 0;
    gScreens[SCREEN_SUB].bgScroll[0][1] = 0 - (GetAbsoluteY(list) - 192);
    gScreens[SCREEN_MAIN].layers = gScreens[SCREEN_MAIN].layers | (SCREEN_LAYER_BG0 | SCREEN_LAYER_BG3);
    gScreens[SCREEN_MAIN].bgScroll[0][0] = 0;
    gScreens[SCREEN_MAIN].bgScroll[0][1] = 0 - (GetAbsoluteY(list) - 192);
    gScreens[SCREEN_MAIN].bgScroll[3][0] = 0;
    gScreens[SCREEN_MAIN].bgScroll[3][1] = 0 - GetAbsoluteY(list);
}
