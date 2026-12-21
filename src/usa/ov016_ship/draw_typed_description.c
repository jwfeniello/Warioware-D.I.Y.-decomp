#include "wwdiy/ship_screen.h"

void GetKeyboardText(Keyboard *, char *);
void DrawCaseText(ShipCase *, char *, int);

/* The keyboard's onChange on the description page
 * (SHIP_CB_KEYBOARD_CHANGE): draws the text typed so far on the package
 * case. The buffer is 76 bytes: the description and room for its end. */
void DrawTypedDescription(ShipScreen *ship) {
    char text[SHIP_DESCRIPTION_BYTES + 4];

    GetKeyboardText(&ship->keyboard, text);
    DrawCaseText(&ship->packageCase, text, 1);
}
