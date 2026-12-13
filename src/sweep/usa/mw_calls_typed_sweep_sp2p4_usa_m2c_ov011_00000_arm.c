/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ExitSceneAndCommitSave_021e0668 ov011_021e0668_usa_m2c_sweep_sp2p4_byte
#define ReturnToPreviousScene target_020022b0
#define PlaySoundEffectAlt target_02005bb0
#define StopSoundAndFreeBuffer target_020061c8
#define CommitSaveWithWorkerSync target_0202c25c
#define gSound target_020ca010
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
/* NAMES END */
#include "wwdiy/staff_roll.h"

void ReturnToPreviousScene(void *);
void PlaySoundEffectAlt(unsigned char *, int);
void StopSoundAndFreeBuffer(unsigned char *);
void CommitSaveWithWorkerSync(unsigned char *);
extern unsigned char gSound[]; /* data_020ca010, the sound manager */
extern unsigned char gSaveManager[];
extern unsigned char gSaveManagerHigh[];

/* STAFF_STEP_EXIT (and _EXIT_3, _EXIT_AFTER_QUIT), when the closing fade
 * ends: stops the music and the pen sound, writes the save data if it
 * changed (SaveManager.dirty; a perfect run sets an unlock) and returns
 * to the scene below (the Factory settings). */
void ExitSceneAndCommitSave_021e0668(StaffRoll *scene) {
    StopSoundAndFreeBuffer(gSound);
    PlaySoundEffectAlt(scene->sounds[STAFF_SOUND_PEN_HANDLE], STAFF_SOUND_STOP);
    if (gSaveManagerHigh[STAFF_SAVE_HIGH_DIRTY] != 0) {
        CommitSaveWithWorkerSync(gSaveManager);
    }
    ReturnToPreviousScene(scene->base.manager);
}
