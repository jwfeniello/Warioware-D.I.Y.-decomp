/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateShipScreen ov016_021deecc_usa_AdvanceSceneScrollPosition
#define FinishShipZoom target_021e3fdc
#define ApplyShipZoom target_021e4034
/* NAMES END */
#include "wwdiy/ship_screen.h"
typedef unsigned char u8;
extern "C" {
void ApplyShipZoom(ShipScreen *), FinishShipZoom(ShipScreen *);
}
/* The scene's control as a C++ object: its virtual slot 3 updates it with
 * the frame time. */
struct Widget {
  virtual void a();
  virtual void b();
  virtual void c();
  virtual void update(int);
};

/* Virtual slot 5 of the ship screen, its frame update: updates the control
 * with the frame time (field SHIP_FRAME_TIME_OFFSET of the virtual base,
 * found through vtable[-3]), then moves the zoom one step towards its
 * target; on arrival FinishShipZoom finishes the move. */
extern "C" void UpdateShipScreen(ShipScreen *ship) {
  int adjust = ((int *)ship->base.vtable)[-3];
  ((Widget *)&ship->base.control)->update(*(int *)((u8 *)ship + adjust + SHIP_FRAME_TIME_OFFSET));
  if (ship->zoom == ship->zoomTarget)
    return;
  ship->zoom += ship->zoomStep;
  ApplyShipZoom(ship);
  if ((ship->zoomStep > 0 && ship->zoom >= ship->zoomTarget) ||
      (ship->zoomStep < 0 && ship->zoom <= ship->zoomTarget)) {
    ship->zoom = ship->zoomTarget;
    FinishShipZoom(ship);
  }
}
