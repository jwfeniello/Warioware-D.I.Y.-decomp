/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressCrateBack ov005_021ed584_usa_m2c
#define PressGameCrate ov005_021ed590_usa_m2c
#define TryCrateItem ov005_021eec68_usa_m2c
#define PressComicCrate ov005_021ed5b0_usa_m2c
#define PressRecordCrate ov005_021ed5a0_usa_m2c
#define SelectCrateSlot target_021ee064
#define LeaveCratePage target_021ee190
#define TryProduct target_02202d18
/* NAMES END */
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
