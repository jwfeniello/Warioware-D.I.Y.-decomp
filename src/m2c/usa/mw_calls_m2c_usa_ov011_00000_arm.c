/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReloadStaffRoll ov011_021df8c0_usa_m2c
#define CallFreeSceneResources_021e0324 ov011_021df8b4_usa_m2c
#define FreeStaffRollResources target_021e0324
#define SetupStaffRoll target_021df8cc
/* NAMES END */
#include "wwdiy/staff_roll.h"

/* func_ov011_021df8cc (not matched yet) sets the staff roll up: frees
 * and loads its files and message bank, lays out the sprites, starts the
 * first section and the music. */
void SetupStaffRoll(StaffRoll *scene);
void FreeStaffRollResources(StaffRoll *scene);

/* Slot 13 of the staff roll's vtable: sets the scene up again. */
void ReloadStaffRoll(StaffRoll *scene) {
    SetupStaffRoll(scene);
}

/* Slot 12 of the staff roll's vtable: FreeStaffRollResources. */
void CallFreeSceneResources_021e0324(StaffRoll *scene) {
    FreeStaffRollResources(scene);
}
