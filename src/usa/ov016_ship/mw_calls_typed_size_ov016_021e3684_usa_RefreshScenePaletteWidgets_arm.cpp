/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectShipLogoColor ov016_021e3684_usa_RefreshScenePaletteWidgets
#define SetControlVisibility target_0200ea20
#define MoveSpriteToObjectPos target_0200f144
#define SeekControlAnimationToEnd target_0200e360
#define SetEntryAnimation target_02011960
#define ActivateButtonAndPlaySound target_02037bd4
#define GetShipLogoPalette target_021e38b8
#define GetShipLogoAnimation target_021e3890
/* NAMES END */
#include "wwdiy/ship_screen.h"
/* ShipSprite.attributes as bit fields. */
struct Attr {
  unsigned short low : 12, palette : 4;
};
extern "C" {
void SetControlVisibility(ShipSprite *, int), MoveSpriteToObjectPos(ShipSprite *, ShipSprite *, int, int),
    SeekControlAnimationToEnd(ShipSprite *), SetEntryAnimation(ShipSprite *, int, int),
    ActivateButtonAndPlaySound(ShipScreen *, ShipSprite *, int, int, int);
unsigned short GetShipLogoPalette(ShipScreen *);
int GetShipLogoAnimation(ShipScreen *);
extern int gShipKind;
}

/* Selects logo colour `selection` (out of range hides the cursor): moves
 * the colour cursor to its button, redraws the eight logo styles in the
 * logo palette (animation set by kind, the second frame when the logo
 * has the package's colour) and updates the logo preview (preview[4]). */
extern "C" void SelectShipLogoColor(ShipScreen *ship, int selection) {
  ship->logoColor = selection;
  if (selection >= 0 && selection < SHIP_COLORS) {
    bool shown = MENU_CONTROL_BITS(&ship->colors[SHIP_COLOR_CURSOR])->visible != 0;
    SetControlVisibility(&ship->colors[SHIP_COLOR_CURSOR], 1);
    MoveSpriteToObjectPos(&ship->colors[SHIP_COLOR_CURSOR], &ship->colors[ship->logoColor], 8,
                    4);
    if (!shown)
      SeekControlAnimationToEnd(&ship->colors[SHIP_COLOR_CURSOR]);
    unsigned short palette = GetShipLogoPalette(ship);
    int same = ship->color == ship->logoColor;
    for (int i = 0; i < SHIP_LOGO_STYLES; i++) {
      ShipSprite *logo = &ship->logos[i];
      SetEntryAnimation(logo, gShipKind, same);
      ((Attr *)&logo->attributes)->palette = palette;
    }
    int animation = GetShipLogoAnimation(ship);
    ActivateButtonAndPlaySound(ship, &ship->preview[4], gShipKind, animation, 0);
    ((Attr *)&ship->preview[4].attributes)->palette = palette;
  } else
    SetControlVisibility(&ship->colors[SHIP_COLOR_CURSOR], 0);
}
