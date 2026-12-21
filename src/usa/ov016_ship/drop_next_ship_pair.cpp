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
