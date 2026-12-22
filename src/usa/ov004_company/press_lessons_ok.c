#include "wwdiy/company.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_game_systems.h"
typedef int s32;
typedef signed char s8;

/* The accesses are volatile and the callback is copied as a two-word
 * struct: the plain forms compile differently. */
#define VOLATILE(field) (*(volatile __typeof__(field) *)&(field))

extern s32 gCompanyCallbacks[];

/* The lessons room's OK button (lessonSprites[15]): fades out to the
 * steps of the selected lesson (COMPANY_CALLBACK_LESSONS_TO_STEPS:
 * SwitchMenuDisplayMode). */
void PressLessonsOk(CompanyScene *scene, CompanySprite *button) {
    ShowButtonStateAndPlaySound(scene, button, 0, 1, 0);
    StartDisplayFade(&scene->fade, SCENE_FADE_OUT, COMPANY_FADE_FRAMES, 1, 1);
    VOLATILE(scene->nextRoom) = COMPANY_ROOM_STEPS;
    {
        struct Point { s32 x, y; } point;
        point.x = VOLATILE(gCompanyCallbacks[COMPANY_CALLBACK_LESSONS_TO_STEPS * 2]);
        point.y = VOLATILE(gCompanyCallbacks[COMPANY_CALLBACK_LESSONS_TO_STEPS * 2 + 1]) - SCENE_CALLBACK_ADJUST;
        *(struct Point *)&VOLATILE(scene->fade.done) = point;
    }
}
