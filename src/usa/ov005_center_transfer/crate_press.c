#include "wwdiy/center.h"
void SelectCrateSlot();
void LeaveCratePage();
void TryProduct();
extern int gCenterEntry;        /* enum CenterEntry */
extern int gCenterCrateKind;

/* The back button of an open crate. */
void PressCrateBack(void) {
    LeaveCratePage();
}

/* The doors of the open crate, one function per kind: SelectCrateSlot finds
 * which of the two was pressed. */
void PressGameCrate(CenterScene *scene, MenuSprite *door) {
    SelectCrateSlot(scene, door, SAVE_KIND_GAME);
}

/* "Try this out?" answered with yes, after the fade: plays the received
 * game, record or comic in its own scene. */
void TryCrateItem(CenterScene *scene) {
    gCenterEntry = CENTER_ENTRY_WAREHOUSE;
    TryProduct(scene, gCenterCrateKind);
}

/* A door of the comic crates (see PressGameCrate). */
void PressComicCrate(CenterScene *scene, MenuSprite *door) {
    SelectCrateSlot(scene, door, SAVE_KIND_COMIC);
}

/* A door of the record crates. */
void PressRecordCrate(CenterScene *scene, MenuSprite *door) {
    SelectCrateSlot(scene, door, SAVE_KIND_RECORD);
}
