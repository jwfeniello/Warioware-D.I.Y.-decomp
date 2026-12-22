#include "wwdiy/company.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_game_systems.h"
typedef int s32;
typedef signed char s8;

/* The accesses are volatile and the callback is copied as a two-word
 * struct: the plain forms compile differently. */
#define VOLATILE(field) (*(volatile __typeof__(field) *)&(field))

extern s32 gCompanyCallbacks[];

/* The problem room's back button (problemSprites[5]): unless the start
 * animation runs (pageStartTime), fades out to the dojo
 * (COMPANY_CALLBACK_PROBLEM_TO_DOJO: SwitchMenuDisplayMode). */
void PressProblemBack(CompanyScene *scene, CompanySprite *button) {
    if (VOLATILE(scene->pageStartTime) == 0) {
        VOLATILE(scene->nextRoom) = COMPANY_ROOM_DOJO;
        ShowButtonStateAndPlaySound(scene, button, 0, 1, 0);
        StartDisplayFade(&scene->fade, SCENE_FADE_OUT, COMPANY_FADE_FRAMES, 1, 1);
        {
            struct Point { s32 x, y; } point;
            point.x = VOLATILE(gCompanyCallbacks[COMPANY_CALLBACK_PROBLEM_TO_DOJO * 2]);
            point.y = VOLATILE(gCompanyCallbacks[COMPANY_CALLBACK_PROBLEM_TO_DOJO * 2 + 1]) - SCENE_CALLBACK_ADJUST;
            *(struct Point *)&VOLATILE(scene->fade.done) = point;
        }
    }
}
