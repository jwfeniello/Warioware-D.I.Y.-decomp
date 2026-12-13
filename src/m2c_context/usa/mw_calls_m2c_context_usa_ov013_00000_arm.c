/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EnterRecordHome ov013_021ded18_usa_context
#define InitPreviewSceneDisplay target_021df0e0
/* NAMES END */
#include "wwdiy/record_home.h"

void InitPreviewSceneDisplay();
/* Set: InitPreviewSceneDisplay does not start the menu music. */
extern unsigned char target_021a2b5e;

/* Sets the screen up (InitPreviewSceneDisplay); unless the current scene
 * mode is the ship scene, it first clears the flag that keeps the menu
 * music from being started again. The two unused arguments are kept from
 * the call signature. */
void EnterRecordHome(RecordHome *home, int unused1, int unused2) {
    if (((RecordHomeManager *)home->base.manager)->mode != RECORD_HOME_SCENE_SHIP) {
        target_021a2b5e = 0;
    }
    InitPreviewSceneDisplay(home);
}
