/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DeclineRetry ov004_021e830c_usa_point_sound
#define ResetMenuSoundState target_02005f8c
#define ShowControlWithParams target_02012198
/* NAMES END */
#include "wwdiy/company.h"
typedef int s32;
typedef signed char s8;

/* The store is volatile: the plain form compiles differently. */
#define VOLATILE(field) (*(volatile __typeof__(field) *)&(field))

extern unsigned char target_020ca010[];   /* probably the menu music player */
extern s32 gCompanyCallbacks[];
void ResetMenuSoundState(unsigned char *player, s32 frames);
void ShowControlWithParams(SceneFade *fade, s32 mode, s32 frames, s32 v, s8 w);

/* "Try again?" no (COMPANY_CALLBACK_RETRY_NO): fades out to the dojo
 * (COMPANY_CALLBACK_RESULT_TO_DOJO: SwitchMenuDisplayMode). */
void DeclineRetry(CompanyScene *scene, CompanySprite *button) {
    struct Point { s32 x, y; } point;
    VOLATILE(scene->nextRoom) = COMPANY_ROOM_DOJO;
    ShowControlWithParams(&scene->fade, SCENE_FADE_OUT, COMPANY_FADE_FRAMES, 1, 1);
    point.x = gCompanyCallbacks[COMPANY_CALLBACK_RESULT_TO_DOJO * 2];
    point.y = gCompanyCallbacks[COMPANY_CALLBACK_RESULT_TO_DOJO * 2 + 1] - SCENE_CALLBACK_ADJUST;
    *(struct Point *)&scene->fade.done = point;
    ResetMenuSoundState(target_020ca010, COMPANY_MUSIC_FADE_FRAMES);
}
