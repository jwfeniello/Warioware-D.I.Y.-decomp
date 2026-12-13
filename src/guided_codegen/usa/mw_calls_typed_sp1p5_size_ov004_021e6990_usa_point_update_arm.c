/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FadeToNextExplanationPicture ov004_021e6990_usa_point_update
#define ShowControlWithParams target_02012198
/* NAMES END */
#include "wwdiy/company.h"
typedef int s32;
typedef signed char s8;

/* The accesses are volatile and the callback is copied as a two-word
 * struct: the plain forms compile differently. */
#define VOLATILE(field) (*(volatile __typeof__(field) *)&(field))

/* fade.engines for a page turn (0x30 at construction). */
#define PAGE_FADE_C8 0x20

extern s32 gCompanyCallbacks[];
void ShowControlWithParams(SceneFade *fade, s32 mode, s32 frames, s32 v, s8 w);

/* The page turn of the explanation pages (HandleMenuRecordNextPage and
 * HandleMenuRecordPrevPage): fades out with fade.engines PAGE_FADE_C8,
 * then RefreshMenuSelectionAndFade shows the new page's picture and fades
 * back in (COMPANY_CALLBACK_SHOW_PAGE_PICTURE). */
void FadeToNextExplanationPicture(CompanyScene *scene) {
    VOLATILE(scene->fade.engines) = PAGE_FADE_C8;
    ShowControlWithParams(&scene->fade, SCENE_FADE_OUT, COMPANY_FADE_FRAMES, 1, 1);
    {
        struct Point { s32 x, y; } point;
        point.x = VOLATILE(gCompanyCallbacks[COMPANY_CALLBACK_SHOW_PAGE_PICTURE * 2]);
        point.y = VOLATILE(gCompanyCallbacks[COMPANY_CALLBACK_SHOW_PAGE_PICTURE * 2 + 1]) - SCENE_CALLBACK_ADJUST;
        *(struct Point *)&VOLATILE(scene->fade.done) = point;
    }
}
