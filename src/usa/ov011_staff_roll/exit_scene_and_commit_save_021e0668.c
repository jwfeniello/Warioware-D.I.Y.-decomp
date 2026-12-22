#include "wwdiy/staff_roll.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_system.h"

extern unsigned char gSound[]; /* data_020ca010, the sound manager */
extern unsigned char gSaveManagerHigh[];

/* STAFF_STEP_EXIT (and _EXIT_3, _EXIT_AFTER_QUIT), when the closing fade
 * ends: stops the music and the pen sound, writes the save data if it
 * changed (SaveManager.dirty; a perfect run sets an unlock) and returns
 * to the scene below (the Factory settings). */
void ExitSceneAndCommitSave_021e0668(StaffRoll *scene) {
    StopStreamEffect(gSound);
    StopSoundEffect(scene->sounds[STAFF_SOUND_PEN_HANDLE], STAFF_SOUND_STOP);
    if (gSaveManagerHigh[STAFF_SAVE_HIGH_DIRTY] != 0) {
        WriteSaveAndWait(gSaveManager);
    }
    ReturnToPreviousScene(scene->base.manager);
}
