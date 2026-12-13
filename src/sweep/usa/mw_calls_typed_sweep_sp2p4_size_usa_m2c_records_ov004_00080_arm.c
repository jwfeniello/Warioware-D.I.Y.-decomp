/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowPreviousHintPage ov004_021e846c_usa_m2c_records_sweep_sp2p4_byte_s
#define SetControlVisibility target_0200ea20
#define ActivateButtonAndPlaySound target_02037bd4
#define FadeToNextExplanationPicture target_021e6990
#define PreviousExplanationPage target_021ea278
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define DrawHintPage target_021e5d04
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/company.h"

extern s16 gCompanyEntry;
void SetControlVisibility(void *, s32);
void MoveWidgetToAbsolutePositionAlt(void *, s16, s32, u16, u8);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
void DrawHintPage(CompanyScene *, s16, u32);
void FadeToNextExplanationPicture(void *);
void PreviousExplanationPage(CompanyScene *);

/* The hint pages are side by side, HINT_PAGE_WIDTH pixels apart;
 * widgets[2] holds the scroll position. */
#define HINT_PAGE_WIDTH 0x100
#define HINT_SCROLL_FRAMES 0x14

/* "Previous page" button of the hint room: unless on the first page,
 * animates the button and hintSprites[0], hides hintSprites[1]-[3],
 * scrolls widgets[2] to the previous page over 20 frames, steps hintPage
 * back (PreviousExplanationPage), redraws the page for the technique
 * gCompanyEntry and calls FadeToNextExplanationPicture. */
void ShowPreviousHintPage(CompanyScene *scene, MenuSprite *pressed) {
    /* The last arguments go through a local, as in the matched code. */
    s32 last;
    s16 technique;
    u8 page;

    page = scene->hintPage;
    technique = gCompanyEntry;
    if (page != 0) {
        last = 0;
        ActivateButtonAndPlaySound(scene, pressed, 0U, 1, last);
        last = 0;
        ActivateButtonAndPlaySound(scene, &scene->hintSprites[0], 0U, 1, last);
        SetControlVisibility(&scene->hintSprites[1], 0);
        SetControlVisibility(&scene->hintSprites[2], 0);
        SetControlVisibility(&scene->hintSprites[3], 0);
        last = 4;
        MoveWidgetToAbsolutePositionAlt(&scene->widgets[2], (s16) (0 - ((page - 1) << 8)), 0, HINT_SCROLL_FRAMES, (u8) last);
        PreviousExplanationPage(scene);
        DrawHintPage(scene, technique, (u32) scene->hintPage);
        FadeToNextExplanationPicture(scene);
    }
}
