/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SendStaffTargetsAway ov011_021e14b8_usa_ResetSceneMotionSlots
/* NAMES END */
#include "wwdiy/staff_roll.h"

/* Ends the section for every target: each one not leaving yet starts
 * leaving (STAFF_TARGET_LEAVE) with its timer reset. Called once the
 * section's touch time is over. */
extern "C" void SendStaffTargetsAway(StaffRoll *scene) {
  for (int i = 0; i < STAFF_TARGETS; i++) {
    StaffTarget *target = &scene->targets[i];
    if (target->state != STAFF_TARGET_LEAVE) {
      target->state = STAFF_TARGET_LEAVE;
      target->timer = 0;
    }
  }
}
