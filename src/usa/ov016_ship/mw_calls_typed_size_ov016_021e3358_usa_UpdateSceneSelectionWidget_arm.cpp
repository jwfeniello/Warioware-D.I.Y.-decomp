/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectShipShape ov016_021e3358_usa_UpdateSceneSelectionWidget
#define SetControlVisibility target_0200ea20
#define ShowButtonStateAndPlaySound target_02037bd4
#define MoveDisplayObjectToObject target_0200f144
#define JumpObjectMotionToEnd target_0200e360
/* NAMES END */
#include "wwdiy/ship_screen.h"
extern "C" {
void SetControlVisibility(ShipSprite *, int), MoveDisplayObjectToObject(ShipSprite *, ShipSprite *, int, int),
    JumpObjectMotionToEnd(ShipSprite *);
/* Sets a sprite's animation (set, index) and plays its sound. */
void ShowButtonStateAndPlaySound(ShipScreen *, ShipSprite *, int set, int animation, int soundOffset);
extern int gShipKind;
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
