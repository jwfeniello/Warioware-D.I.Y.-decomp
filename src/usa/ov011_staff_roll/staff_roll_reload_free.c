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
