/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectShipLogoStyle ov016_021e37c4_usa_pointees
#define SetControlVisibility target_0200ea20
#define GetShipLogoAnimation target_021e3890
#define SeekControlAnimationToEnd target_0200e360
#define MoveSpriteToObjectPos target_0200f144
#define ActivateButtonAndPlaySound target_02037bd4_a3731669319
/* NAMES END */
#include "wwdiy/ship_screen.h"

extern int gShipKind;
int GetShipLogoAnimation(ShipScreen *);
unsigned int SeekControlAnimationToEnd(ShipSprite *);
void SetControlVisibility(ShipSprite *, int);
void MoveSpriteToObjectPos(ShipSprite *, ShipSprite *, unsigned short, int);

/* Selects logo style `style` (0-8; out of range hides the cursor): moves
 * the logo cursor to its button (jumping there when it was hidden) and
 * shows the logo preview (preview[4]) with the style. */
void SelectShipLogoStyle(ShipScreen *ship, int style) {
    extern void ActivateButtonAndPlaySound(ShipScreen *, ShipSprite *, int, int, int);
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
        MoveSpriteToObjectPos(&ship->logos[SHIP_LOGO_CURSOR], &ship->logos[ship->logoStyle], 8U, 4);
        if (shown == 0) {
            SeekControlAnimationToEnd(&ship->logos[SHIP_LOGO_CURSOR]);
        }
        animation = GetShipLogoAnimation(ship);
        ActivateButtonAndPlaySound(ship, &ship->preview[4], gShipKind, animation, 0);
        return;
    }
    SetControlVisibility(&ship->logos[SHIP_LOGO_CURSOR], 0);
}
