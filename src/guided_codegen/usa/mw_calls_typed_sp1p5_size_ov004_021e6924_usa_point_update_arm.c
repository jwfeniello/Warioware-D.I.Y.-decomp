/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CloseSavingWindowAndStartJob ov004_021e6924_usa_point_update
#define ShowControlWithParams target_02012198
#define CancelPromptWindow target_020387d4
/* NAMES END */
#include "wwdiy/company.h"
typedef int s32;
typedef signed char s8;

/* The accesses are volatile and the callback is copied as a two-word
 * struct: the plain forms compile differently. */
#define VOLATILE(field) (*(volatile __typeof__(field) *)&(field))

/* Byte 0xD3 of data_0219f010 (layout unknown): set while the saving
 * window is open (OpenSceneActionPrompt_021e6848), as in ov013. */
#define SYSTEM_BUSY 0xD3

extern s8 target_0219f010[];
extern s32 gCompanyCallbacks[];
void ShowControlWithParams(SceneFade *fade, s32 mode, s32 frames, s32 v, s8 w);
void CancelPromptWindow(CompanyScene *scene);

/* The end of the saving window that OpenSceneActionPrompt_021e6848 opens
 * before a job starts (COMPANY_CALLBACK_SAVED_START_JOB): closes the
 * prompt, clears the busy byte and fades out to the job editor
 * (COMPANY_CALLBACK_START_SAVED_JOB: ExitSceneToMode15). */
void CloseSavingWindowAndStartJob(CompanyScene *scene) {
    CancelPromptWindow(scene);
    VOLATILE(target_0219f010[SYSTEM_BUSY]) = 0;
    ShowControlWithParams(&scene->fade, SCENE_FADE_OUT, COMPANY_FADE_FRAMES, 1, 1);
    {
        struct Point { s32 x, y; } point;
        point.x = VOLATILE(gCompanyCallbacks[COMPANY_CALLBACK_START_SAVED_JOB * 2]);
        point.y = VOLATILE(gCompanyCallbacks[COMPANY_CALLBACK_START_SAVED_JOB * 2 + 1]) - SCENE_CALLBACK_ADJUST;
        *(struct Point *)&VOLATILE(scene->fade.done) = point;
    }
}
