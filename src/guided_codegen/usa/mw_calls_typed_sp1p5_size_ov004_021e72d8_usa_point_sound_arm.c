/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressClassBack ov004_021e72d8_usa_point_sound
#define ResetMenuSoundState target_02005f8c
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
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
void ActivateButtonAndPlaySound(CompanyScene *scene, CompanySprite *button, s32 state, s32 animation, s32 sound);

/* The class room's back button (classSprites[17]): fades out to the
 * lobby (COMPANY_CALLBACK_CLASS_TO_LOBBY: SwitchMenuDisplayMode). */
void PressClassBack(CompanyScene *scene, CompanySprite *button) {
    struct Point { s32 x, y; } point;
    ActivateButtonAndPlaySound(scene, button, 0, 1, 0);
    VOLATILE(scene->nextRoom) = COMPANY_ROOM_LOBBY;
    ShowControlWithParams(&scene->fade, SCENE_FADE_OUT, COMPANY_FADE_FRAMES, 1, 1);
    point.x = gCompanyCallbacks[COMPANY_CALLBACK_CLASS_TO_LOBBY * 2];
    point.y = gCompanyCallbacks[COMPANY_CALLBACK_CLASS_TO_LOBBY * 2 + 1] - SCENE_CALLBACK_ADJUST;
    *(struct Point *)&scene->fade.done = point;
    ResetMenuSoundState(target_020ca010, COMPANY_MUSIC_FADE_FRAMES);
}
