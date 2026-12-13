/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AcceptBrand ov004_021e9efc_usa_point_update
#define ShowControlWithParams target_02012198
#define GetKeyboardResult target_0203b55c
/* NAMES END */
#include "wwdiy/company.h"
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;

/* The accesses are volatile and the callback is copied as a two-word
 * struct: the plain forms compile differently. The copy loop tests its
 * destination for null as the retail code does; without the (u8 *) cast
 * the compiler drops that test. */
#define VOLATILE(field) (*(volatile __typeof__(field) *)&(field))

/* fade.engines before this fade (0x30 at construction). */
#define BRAND_FADE_C8 0x10
#define BRAND_FADE_FRAMES 8

extern s32 gCompanyCallbacks[];
extern u8 gSaveBrand;
void ShowControlWithParams(SceneFade *fade, s32 mode, s32 frames, s32 v, s8 w);
void GetKeyboardResult(Keyboard *keyboard, u8 *text, s32 v);

/* The keyboard's onConfirm once the brand is typed
 * (COMPANY_CALLBACK_BRAND_TYPED): copies the text into brand and the save's
 * brand (gSaveBrand), then fades out and sets up the class room again
 * (COMPANY_CALLBACK_BRAND_DONE: SetUpMenuTransitionDisplay). */
void AcceptBrand(CompanyScene *scene) {
    s32 i;
    u8 *dest;

    GetKeyboardResult(&scene->keyboard, scene->brand, 0);
    dest = (u8 *)&gSaveBrand;
    if (dest != 0) {
        i = 0;
        do {
            u8 c = VOLATILE(scene->brand[i]);
            i += 1;
            *dest = c;
            dest += 1;
        } while (i < COMPANY_BRAND_SIZE);
    }
    VOLATILE(scene->fade.engines) = BRAND_FADE_C8;
    ShowControlWithParams(&scene->fade, SCENE_FADE_OUT, COMPANY_FADE_FRAMES, BRAND_FADE_FRAMES, 1);
    {
        struct Point { s32 x, y; } point;
        point.x = VOLATILE(gCompanyCallbacks[COMPANY_CALLBACK_BRAND_DONE * 2]);
        point.y = VOLATILE(gCompanyCallbacks[COMPANY_CALLBACK_BRAND_DONE * 2 + 1]) - SCENE_CALLBACK_ADJUST;
        *(struct Point *)&VOLATILE(scene->fade.done) = point;
    }
}
