#include "wwdiy/company.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_system.h"
typedef int s32;
typedef signed char s8;

/* The store is volatile: the plain form compiles differently. */
#define VOLATILE(field) (*(volatile __typeof__(field) *)&(field))

extern unsigned char gSound[];   /* probably the menu music player */
extern s32 gCompanyCallbacks[];

/* "Try again?" no (COMPANY_CALLBACK_RETRY_NO): fades out to the dojo
 * (COMPANY_CALLBACK_RESULT_TO_DOJO: SwitchMenuDisplayMode). */
void DeclineRetry(CompanyScene *scene, CompanySprite *button) {
    struct Point { s32 x, y; } point;
    VOLATILE(scene->nextRoom) = COMPANY_ROOM_DOJO;
    StartDisplayFade(&scene->fade, SCENE_FADE_OUT, COMPANY_FADE_FRAMES, 1, 1);
    point.x = gCompanyCallbacks[COMPANY_CALLBACK_RESULT_TO_DOJO * 2];
    point.y = gCompanyCallbacks[COMPANY_CALLBACK_RESULT_TO_DOJO * 2 + 1] - SCENE_CALLBACK_ADJUST;
    *(struct Point *)&scene->fade.done = point;
    StopMusic(gSound, COMPANY_MUSIC_FADE_FRAMES);
}
