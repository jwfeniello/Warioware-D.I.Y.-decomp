#include "wwdiy/ship_screen.h"
#include "wwdiy/decls/main_data.h"
extern "C" {
void SetControlVisibility(ShipSprite *, int), MoveDisplayObjectToObject(ShipSprite *, ShipSprite *, int, int),
    JumpObjectMotionToEnd(ShipSprite *);
/* Sets a sprite's animation (set, index) and plays its sound. */
void ShowButtonStateAndPlaySound(ShipScreen *, ShipSprite *, int set, int animation, int soundOffset);
}

/* Selects package shape `selection` (comics always 0; out of range hides
 * the cursor): moves the shape cursor to its button (jumping there when it
 * was hidden), gives the cursor the kind's animation (games: one per
 * shape) and the shape preview (preview[3]) the shape. */
extern "C" void SelectShipShape(ShipScreen *ship, int selection) {
  if (gShipKind == SHIP_KIND_COMIC)
    selection = 0;
  ship->shape = selection;
  if (selection >= 0 && selection < SHIP_SHAPES) {
    bool shown = MENU_CONTROL_BITS(&ship->shapes[SHIP_SHAPE_CURSOR])->visible != 0;
    SetControlVisibility(&ship->shapes[SHIP_SHAPE_CURSOR], 1);
    MoveDisplayObjectToObject(&ship->shapes[SHIP_SHAPE_CURSOR], &ship->shapes[ship->shape], 8, 4);
    if (!shown)
      JumpObjectMotionToEnd(&ship->shapes[SHIP_SHAPE_CURSOR]);
    ShowButtonStateAndPlaySound(ship, &ship->shapes[SHIP_SHAPE_CURSOR], gShipKind,
                               gShipKind == SHIP_KIND_GAME ? ship->shape : 0, 0);
    ShowButtonStateAndPlaySound(ship, &ship->preview[3], gShipKind, ship->shape % 8, 0);
  } else
    SetControlVisibility(&ship->shapes[SHIP_SHAPE_CURSOR], 0);
}
