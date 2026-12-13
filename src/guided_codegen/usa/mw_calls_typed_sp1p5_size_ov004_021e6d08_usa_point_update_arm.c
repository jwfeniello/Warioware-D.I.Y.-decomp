/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartSelectedJob ov004_021e6d08_usa_point_update
#define gSaveManagerHigh target_021cad24
#define OpenJobSavingWindow target_021e6848
#define gSaveManager target_021a2d24
#define ShowControlWithParams target_02012198
#define OpenRecordEntry target_0202bff0
#define ActivateButtonAndPlaySound target_02037bd4
#define GetCompanyListSelection target_021ea560
/* NAMES END */
#include "wwdiy/company.h"
#include "wwdiy/save.h"
typedef int s32;
typedef signed char s8;

/* The accesses are volatile and the callback is copied as a two-word
 * struct: the plain forms compile differently. */
#define VOLATILE(field) (*(volatile __typeof__(field) *)&(field))
/* SaveManager.selection[0] (0x28B48), reached through gSaveManagerHigh. */
#define HIGH_SELECTION(high) (*(s32 *)((u8 *)&(high) + (0x28B48 - SAVE_MANAGER_HIGH)))

/* data_021b5d24: SaveManager.workBuffers[1], where a job is loaded. */
extern u8 target_021b5d24[];
extern u8 gCompanyRoom;
extern SaveManagerHigh gSaveManagerHigh;
extern SaveManager gSaveManager;
extern s32 gCompanyCallbacks[];
void ShowControlWithParams(SceneFade *fade, s32 mode, s32 frames, s32 v, s8 w);
void OpenRecordEntry(SaveManager *save, u8 *buffer, s32 kind, s32 group, s32 index);
void ActivateButtonAndPlaySound(CompanyScene *scene, CompanySprite *button, s32 state, s32 animation, s32 sound);
void OpenJobSavingWindow(CompanyScene *scene);
s32 GetCompanyListSelection(CompanyScene *scene, s32 room);

/* The jobs room's OK button (jobSprites[4]): loads the selected job (save
 * group COMPANY_SAVE_GROUP_JOBS) into work buffer 1 and remembers it in
 * the save manager's selection. When that left the save dirty, the saving
 * window opens first (OpenJobSavingWindow); otherwise the scene
 * fades out to the job editor (COMPANY_CALLBACK_START_JOB: ExitSceneToMode15). */
void StartSelectedJob(CompanyScene *scene, CompanySprite *button) {
    u8 room = gCompanyRoom;
    s32 job;

    ActivateButtonAndPlaySound(scene, button, 0, 1, 0);
    job = GetCompanyListSelection(scene, room);
    VOLATILE(HIGH_SELECTION(gSaveManagerHigh)) = job;
    OpenRecordEntry(&gSaveManager, target_021b5d24, 0, COMPANY_SAVE_GROUP_JOBS, job);
    if (VOLATILE(gSaveManagerHigh.dirty) != 0) {
        OpenJobSavingWindow(scene);
        return;
    }
    ShowControlWithParams(&scene->fade, SCENE_FADE_OUT, COMPANY_FADE_FRAMES, 1, 1);
    {
        struct Point { s32 x, y; } point;
        point.x = VOLATILE(gCompanyCallbacks[COMPANY_CALLBACK_START_JOB * 2]);
        point.y = VOLATILE(gCompanyCallbacks[COMPANY_CALLBACK_START_JOB * 2 + 1]) - SCENE_CALLBACK_ADJUST;
        *(struct Point *)&VOLATILE(scene->fade.done) = point;
    }
}
