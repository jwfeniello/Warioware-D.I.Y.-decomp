/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowNextExplanationPage ov004_021e8380_usa_cache_types
#define SetControlVisibility target_0200ea20
#define DrawHintPage target_021e5d04
#define ActivateButtonAndPlaySound target_02037bd4
#define FadeToNextExplanationPicture target_021e6990
#define gTechniquePageCounts target_021ea6dc
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define NextExplanationPage target_021ea244
/* NAMES END */
#include "wwdiy/company.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

/* The pages lie side by side on BG0 (DrawHintPage); widgets[2]
 * scrolls it, PAGE_WIDTH pixels a page, over PAGE_FRAMES frames. */
#define PAGE_WIDTH 0x100
#define PAGE_FRAMES 0x14

/* data_ov004_021ea6dc: the number of explanation pages per technique. */
extern u8 gTechniquePageCounts[];
extern s16 gCompanyEntry;
void SetControlVisibility(CompanySprite *, s32);
void MoveWidgetToAbsolutePositionAlt(MenuWidget *, s16, s32, u16, u8);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
void DrawHintPage(CompanyScene *, s16, u32);
void FadeToNextExplanationPicture(void *);
void NextExplanationPage(CompanyScene *);

/* The explanation pages' next button (hintSprites[5]): unless on the last
 * page, hides the page number, scrolls BG0 to the next page, draws it and
 * fades the picture over to it (FadeToNextExplanationPicture). */
void ShowNextExplanationPage(CompanyScene *scene, CompanySprite *button)
{
  s16 technique;
  u8 page;
  technique = gCompanyEntry;
  page = scene->hintPage;
  if (page < gTechniquePageCounts[technique] - 1) {
    ActivateButtonAndPlaySound(scene, button, 0U, 1, 0);
    ActivateButtonAndPlaySound(scene, &scene->hintSprites[0], 0U, 1, 0);
    SetControlVisibility(&scene->hintSprites[1], 0);
    SetControlVisibility(&scene->hintSprites[2], 0);
    SetControlVisibility(&scene->hintSprites[3], 0);
    MoveWidgetToAbsolutePositionAlt(&scene->widgets[2], (s16) ((-PAGE_WIDTH) - (page << 8)), 0,
                                    PAGE_FRAMES, 4);
    NextExplanationPage(scene);
    DrawHintPage(scene, technique, (u32) scene->hintPage);
    FadeToNextExplanationPicture(scene);
  }
}
