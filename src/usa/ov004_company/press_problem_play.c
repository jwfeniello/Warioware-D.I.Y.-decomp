#include "wwdiy/company.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_system.h"
typedef int s32;
typedef signed char s8;

extern unsigned char gSound[];   /* probably the menu music player */
extern s32 gCompanyCallbacks[];

/* problemSprites[7]: unless the start animation runs (pageStartTime),
 * fades out and plays the technique's game (COMPANY_CALLBACK_PLAY_TECHNIQUE:
 * ResetSceneModeSettings, microgame play). */
void PressProblemPlay(CompanyScene *scene, CompanySprite *button) {
    struct Point { s32 x, y; } point;
    if (scene->pageStartTime != 0)
        return;
    ShowButtonStateAndPlaySound(scene, button, 0, 1, 0);
    StartDisplayFade(&scene->fade, SCENE_FADE_OUT, COMPANY_FADE_FRAMES, 1, 1);
    point.x = gCompanyCallbacks[COMPANY_CALLBACK_PLAY_TECHNIQUE * 2];
    point.y = gCompanyCallbacks[COMPANY_CALLBACK_PLAY_TECHNIQUE * 2 + 1] - SCENE_CALLBACK_ADJUST;
    *(struct Point *)&scene->fade.done = point;
    StopMusic(gSound, COMPANY_MUSIC_FADE_FRAMES);
}
