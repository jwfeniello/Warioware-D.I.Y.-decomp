/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawTypedDescription ov016_021e1220_usa_m2c_sweep_sp2p4_frame_4c
#define GetKeyboardText target_0203b3d0
#define DrawCaseText target_020416b0
/* NAMES END */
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
