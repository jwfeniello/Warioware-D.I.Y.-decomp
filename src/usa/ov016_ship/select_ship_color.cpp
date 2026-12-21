#include "wwdiy/ship_screen.h"
typedef unsigned char u8;
typedef unsigned short u16;
/* PaletteBuffer (wwdiy/scene.h) with `colors` read as volatile, which
 * keeps the retail load order. */
struct Palette {
  int count;
  u16 *volatile colors;
  int flags;
};
extern "C" {
void SetControlVisibility(ShipSprite *, int), MoveDisplayObjectToObject(ShipSprite *, ShipSprite *, int, int),
    JumpObjectMotionToEnd(ShipSprite *);
int GetPaletteIndexForTarget(int);
/* SelectShipColor_data_021e421c: per package colour, the palette entry the backdrop
 * takes (0x3F + 16 * colour). */
extern const u8 target_021e421c[];
}
/* ShipSprite.attributes as bit fields. */
struct Attribute {
  unsigned short low : 12, palette : 4;
};

/* Assignment through references: keeps the order of loads and stores of the
 * retail code. */
template <class Out, class T>
inline void assignField(Out &destination, const T &value) {
  destination = value;
}

/* Selects package colour `selection` (out of range hides the cursor):
 * moves the colour cursor to its button (jumping there when the cursor was
 * hidden), gives the main BG backdrop the colour's shade and the shape
 * preview (preview[3]) the colour's palette. */
extern "C" void SelectShipColor(ShipScreen *ship, int selection) {
  ship->color = selection;
  if (selection >= 0 && selection < SHIP_COLORS) {
    bool shown = MENU_CONTROL_BITS(&ship->colors[SHIP_COLOR_CURSOR])->visible != 0;
    SetControlVisibility(&ship->colors[SHIP_COLOR_CURSOR], 1);
    MoveDisplayObjectToObject(&ship->colors[SHIP_COLOR_CURSOR], &ship->colors[ship->color], 8, 4);
    if (!shown)
      JumpObjectMotionToEnd(&ship->colors[SHIP_COLOR_CURSOR]);
    Palette *p = (Palette *)&gPalettes[GetPaletteIndexForTarget(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 2)];
    assignField(p->colors[PALETTE_BACKDROP], p->colors[target_021e421c[ship->color]]);
    ((Attribute *)&ship->preview[3].attributes)->palette = (u16)ship->color;
  } else
    SetControlVisibility(&ship->colors[SHIP_COLOR_CURSOR], 0);
}
