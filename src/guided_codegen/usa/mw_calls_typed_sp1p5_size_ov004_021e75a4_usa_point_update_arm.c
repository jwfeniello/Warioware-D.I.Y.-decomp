/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressLessonsOk ov004_021e75a4_usa_point_update
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "wwdiy/company.h"
typedef int s32;
typedef signed char s8;

/* The accesses are volatile and the callback is copied as a two-word
 * struct: the plain forms compile differently. */
#define VOLATILE(field) (*(volatile __typeof__(field) *)&(field))

extern s32 gCompanyCallbacks[];
void ShowControlWithParams(SceneFade *fade, s32 mode, s32 frames, s32 v, s8 w);
void ActivateButtonAndPlaySound(CompanyScene *scene, CompanySprite *button, s32 state, s32 animation, s32 sound);

/* The lessons room's OK button (lessonSprites[15]): fades out to the
 * steps of the selected lesson (COMPANY_CALLBACK_LESSONS_TO_STEPS:
 * SwitchMenuDisplayMode). */
void PressLessonsOk(CompanyScene *scene, CompanySprite *button) {
    ActivateButtonAndPlaySound(scene, button, 0, 1, 0);
    ShowControlWithParams(&scene->fade, SCENE_FADE_OUT, COMPANY_FADE_FRAMES, 1, 1);
    VOLATILE(scene->nextRoom) = COMPANY_ROOM_STEPS;
    {
        struct Point { s32 x, y; } point;
        point.x = VOLATILE(gCompanyCallbacks[COMPANY_CALLBACK_LESSONS_TO_STEPS * 2]);
        point.y = VOLATILE(gCompanyCallbacks[COMPANY_CALLBACK_LESSONS_TO_STEPS * 2 + 1]) - SCENE_CALLBACK_ADJUST;
        *(struct Point *)&VOLATILE(scene->fade.done) = point;
    }
}
