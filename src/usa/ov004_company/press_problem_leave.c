#include "wwdiy/company.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_system.h"
typedef int s32;
typedef signed char s8;

extern unsigned char gSound[];   /* probably the menu music player */
extern s32 gCompanyCallbacks[];

/* problemSprites[6] (shown instead of the start and back buttons while
 * gCompanyEntryMode is COMPANY_ENTRY_PROBLEM): unless the start animation runs (pageStartTime),
 * fades out and leaves the scene (COMPANY_CALLBACK_PROBLEM_LEAVE:
 * ExitMenuSceneAndUpdateState, which makes the result room the next room
 * shown). */
void PressProblemLeave(CompanyScene *scene, CompanySprite *button) {
    struct Point { s32 x, y; } point;
    if (scene->pageStartTime != 0)
        return;
    ShowButtonStateAndPlaySound(scene, button, 0, 1, 0);
    StartDisplayFade(&scene->fade, SCENE_FADE_OUT, COMPANY_FADE_FRAMES, 1, 1);
    point.x = gCompanyCallbacks[COMPANY_CALLBACK_PROBLEM_LEAVE * 2];
    point.y = gCompanyCallbacks[COMPANY_CALLBACK_PROBLEM_LEAVE * 2 + 1] - SCENE_CALLBACK_ADJUST;
    *(struct Point *)&scene->fade.done = point;
    StopMusic(gSound, COMPANY_MUSIC_FADE_FRAMES);
}
