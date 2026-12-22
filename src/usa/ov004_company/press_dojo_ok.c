#include "wwdiy/company.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_game_systems.h"
typedef int s32;
typedef signed char s8;

/* The accesses are volatile and the callback is copied as a two-word
 * struct: the plain forms compile differently. */
#define VOLATILE(field) (*(volatile __typeof__(field) *)&(field))

extern s32 gCompanyCallbacks[];

/* The dojo's OK button (dojoSprites[71]): fades out to the selected
 * technique's problem room (COMPANY_CALLBACK_DOJO_TO_PROBLEM:
 * SwitchMenuDisplayMode). */
void PressDojoOk(CompanyScene *scene, CompanySprite *button) {
    VOLATILE(scene->nextRoom) = COMPANY_ROOM_PROBLEM;
    ShowButtonStateAndPlaySound(scene, button, 0, 1, 0);
    StartDisplayFade(&scene->fade, SCENE_FADE_OUT, COMPANY_FADE_FRAMES, 1, 1);
    {
        struct Point { s32 x, y; } point;
        point.x = VOLATILE(gCompanyCallbacks[COMPANY_CALLBACK_DOJO_TO_PROBLEM * 2]);
        point.y = VOLATILE(gCompanyCallbacks[COMPANY_CALLBACK_DOJO_TO_PROBLEM * 2 + 1]) - SCENE_CALLBACK_ADJUST;
        *(struct Point *)&VOLATILE(scene->fade.done) = point;
    }
}
