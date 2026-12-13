/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShipCreation ov016_021e0694_usa_InitializeSelectedSceneRecord
#define gSaveManager target_021a2d24
#define gEditLock target_021a2c24
#define IncrementSaveCountersAndUpdate target_0202b3e8
#define SetControlVisibility target_0200ea20
#define IncrementLifetimeCounterAndResetWork target_0202b318
#define IncrementCounter06c8AndResetWork target_0202b380
#define ComputeRecordChecksum target_0202d8dc
#define ComputeSaveRecordChecksum target_0202d914
#define StartOwnSavingWindow target_021e07a8
#define AdvanceLessonAndStartSavingWindow target_021e0810
#define FinishJobAndStartSavingWindow target_021e0984
/* NAMES END */
#include "wwdiy/ship_screen.h"
typedef unsigned char u8;
extern "C" {
extern SceneCallback gShipCallbacks[];
extern int gEditLock, gShipKind;
extern u8 gSaveManager[];
void SetControlVisibility(ShipList *, int), IncrementLifetimeCounterAndResetWork(u8 *, int),
    IncrementCounter06c8AndResetWork(u8 *, int), IncrementSaveCountersAndUpdate(u8 *), ComputeRecordChecksum(ShipHeader *),
    ComputeSaveRecordChecksum(ShipHeader *), StartOwnSavingWindow(ShipScreen *), AdvanceLessonAndStartSavingWindow(ShipScreen *),
    FinishJobAndStartSavingWindow(ShipScreen *);
}

/* Ships the creation (from the start of the shipping animation): locks
 * the screen, sets the saving window's `done` (SHIP_CB_SAVED), shows
 * savedList, counts the shipping in the save (own creations:
 * lifetimeCounters[kind], which also clears the kind's work data;
 * lessons: unknown06c8[kind]; jobs: IncrementSaveCountersAndUpdate),
 * updates the creation's checksums and starts the saving window. */
extern "C" void ShipCreation(ShipScreen *ship) {
  ship->base.control.flags |= SCENE_CONTROL_LOCKED;
  SHIP_SET_CALLBACK(ship->savingWindow.sprite.done, SHIP_CB_SAVED);
  SetControlVisibility(&ship->savedList, 1);
  switch (gEditLock) {
  case SHIP_EDIT_OWN:
    IncrementLifetimeCounterAndResetWork(gSaveManager, gShipKind);
    break;
  case SHIP_EDIT_LESSON:
    IncrementCounter06c8AndResetWork(gSaveManager, gShipKind);
    break;
  case SHIP_EDIT_JOB:
    IncrementSaveCountersAndUpdate(gSaveManager);
    break;
  }
  ComputeRecordChecksum(ship->creation);
  ComputeSaveRecordChecksum(ship->creation);
  switch (gEditLock) {
  case SHIP_EDIT_OWN:
    StartOwnSavingWindow(ship);
    break;
  case SHIP_EDIT_LESSON:
    AdvanceLessonAndStartSavingWindow(ship);
    break;
  case SHIP_EDIT_JOB:
    FinishJobAndStartSavingWindow(ship);
    break;
  }
}
