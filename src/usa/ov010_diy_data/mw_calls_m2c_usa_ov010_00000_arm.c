/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallSetUpDiyData ov010_021dea7c_usa_m2c
#define CallReleaseDiyDataResources ov010_021dea70_usa_m2c
#define LeaveDiyData ov010_021df6cc_usa_m2c
#define ReleaseDiyDataResources target_021df424
#define ReturnToPreviousScene target_020022b0
#define StopSoundAndFreeBuffer target_020061c8
#define CommitSaveWithWorkerSync target_0202c25c
#define SetUpDiyData target_021dea88
#define gSound target_020ca010
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
/* NAMES END */
#include "wwdiy/diy_data.h"
#include "wwdiy/save.h"

void ReturnToPreviousScene(void *manager);
void StopSoundAndFreeBuffer(void *player);
void CommitSaveWithWorkerSync(void *save);
void SetUpDiyData(DiyData *data);
void ReleaseDiyDataResources(DiyData *data);
/* data_020ca010, probably the menu music player (record_home.h). */
extern int gSound;
extern unsigned char target_0219f010[];
extern int gSaveManager;
extern SaveManagerHigh gSaveManagerHigh;

/* Calls the screen setup func_ov010_021dea88 (a slot of the scene's
 * vtable). */
void CallSetUpDiyData(DiyData *data) {
    SetUpDiyData(data);
}

/* Calls ReleaseDiyDataResources (slot 12 of the scene's vtable). */
void CallReleaseDiyDataResources(DiyData *data) {
    ReleaseDiyDataResources(data);
}

/* Leaves the screen (DIY_DATA_HANDLER_LEAVE, after the back button's
 * fade-out): clears the system values, stops the menu sound, writes the
 * save if it is dirty (a medal was looked at) and returns to the scene
 * below, probably the studio. */
void LeaveDiyData(DiyData *data) {
    *(int *)(target_0219f010 + DIY_DATA_SYSTEM_D8) = 0;
    *(signed char *)(target_0219f010 + DIY_DATA_SYSTEM_BUSY) = 0;
    StopSoundAndFreeBuffer(&gSound);
    if (gSaveManagerHigh.dirty != 0) {
        CommitSaveWithWorkerSync(&gSaveManager);
    }
    ReturnToPreviousScene(data->base.manager);
}
