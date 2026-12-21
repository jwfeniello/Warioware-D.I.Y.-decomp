#include "wwdiy/ship_screen.h"
typedef unsigned char u8;
extern "C" {
extern SceneCallback gShipCallbacks[];
extern int gEditLock, gShipKind;
extern u8 gSaveManager[];
void SetControlVisibility(ShipList *, int), CountShippedCreation(u8 *, int),
    CountShippedJobOrLesson(u8 *, int), CountShippedJobGame(u8 *), SetCreationHeaderChecksum(ShipHeader *),
    SetCreationBodyChecksum(ShipHeader *), StartOwnSavingWindow(ShipScreen *), AdvanceLessonAndStartSavingWindow(ShipScreen *),
    FinishJobAndStartSavingWindow(ShipScreen *);
}

/* Ships the creation (from the start of the shipping animation): locks
 * the screen, sets the saving window's `done` (SHIP_CB_SAVED), shows
 * savedList, counts the shipping in the save (own creations:
 * creationsShipped[kind], which also clears the kind's work data;
 * lessons: jobsShipped[kind]; jobs: CountShippedJobGame),
 * updates the creation's checksums and starts the saving window. */
extern "C" void ShipCreation(ShipScreen *ship) {
  ship->base.control.flags |= SCENE_CONTROL_LOCKED;
  SHIP_SET_CALLBACK(ship->savingWindow.sprite.done, SHIP_CB_SAVED);
  SetControlVisibility(&ship->savedList, 1);
  switch (gEditLock) {
  case SHIP_EDIT_OWN:
    CountShippedCreation(gSaveManager, gShipKind);
    break;
  case SHIP_EDIT_LESSON:
    CountShippedJobOrLesson(gSaveManager, gShipKind);
    break;
  case SHIP_EDIT_JOB:
    CountShippedJobGame(gSaveManager);
    break;
  }
  SetCreationHeaderChecksum(ship->creation);
  SetCreationBodyChecksum(ship->creation);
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
