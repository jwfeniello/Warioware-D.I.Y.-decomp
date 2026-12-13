/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DropNextShipPair ov016_021e1f44_usa_ShowNextWidgetPair
#define DropShipSprite target_021e2d30
#define SetControlVisibility target_0200ea20
/* NAMES END */
#include "wwdiy/ship_screen.h"
extern "C" {
void SetControlVisibility(ShipSprite *, int), DropShipSprite(ShipScreen *, ShipSprite *);
}

/* SHIP_CB_NEXT_PAIR, conveyorList's keyframe callback: shows conveyor pair
 * animationStep (package and logo) and drops it through the screens
 * (DropShipSprite), then moves on to the next of the eight pairs. */
extern "C" void DropNextShipPair(ShipScreen *ship) {
  int i = ship->animationStep * 2;
  ShipSprite *first = &ship->conveyor[i];
  SetControlVisibility(first, 1);
  ShipSprite *second = &ship->conveyor[i + 1];
  SetControlVisibility(second, 1);
  DropShipSprite(ship, first);
  DropShipSprite(ship, second);
  ship->animationStep = (ship->animationStep + 1) % SHIP_CONVEYOR_PAIRS;
}
