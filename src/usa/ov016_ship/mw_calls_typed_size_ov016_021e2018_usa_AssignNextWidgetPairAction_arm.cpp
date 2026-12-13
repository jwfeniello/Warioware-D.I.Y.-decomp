/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckShipSaved ov016_021e2018_usa_AssignNextWidgetPairAction
#define gNoCallback target_020bfc00
/* NAMES END */
#include "wwdiy/ship_screen.h"
extern "C" {
extern SceneCallback gShipCallbacks[], gNoCallback;
}

/* SHIP_CB_WAIT_SAVED, conveyorList's step: once the save has ended
 * (saveDone), the pair coming next gets SHIP_CB_TRUCK_ARRIVE as its `done`,
 * and the list stops waiting and stops repeating its keyframes (motion
 * flag bit 1). */
extern "C" void CheckShipSaved(ShipScreen *ship, ShipList *list) {
  if (ship->saveDone) {
    int index = ship->animationStep * 2;
    SceneCallback action = gShipCallbacks[SHIP_CB_TRUCK_ARRIVE];
    action.adjust -= SCENE_CALLBACK_ADJUST;
    ship->conveyor[index].done = action;
    list->step = gNoCallback;
    list->motionFlags &= ~2;
  }
}
