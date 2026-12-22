#include "wwdiy/company.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/ov004_company.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

/* The pages lie side by side on BG0 (DrawHintPage); widgets[2]
 * scrolls it, PAGE_WIDTH pixels a page, over PAGE_FRAMES frames. */
#define PAGE_WIDTH 0x100
#define PAGE_FRAMES 0x14

void DrawHintPage(CompanyScene *, s16, u32);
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
    ShowButtonStateAndPlaySound(scene, button, 0U, 1, 0);
    ShowButtonStateAndPlaySound(scene, &scene->hintSprites[0], 0U, 1, 0);
    SetControlVisibility(&scene->hintSprites[1], 0);
    SetControlVisibility(&scene->hintSprites[2], 0);
    SetControlVisibility(&scene->hintSprites[3], 0);
    MoveDisplayObjectTo(&scene->widgets[2], (s16) ((-PAGE_WIDTH) - (page << 8)), 0,
                                    PAGE_FRAMES, 4);
    NextExplanationPage(scene);
    DrawHintPage(scene, technique, (u32) scene->hintPage);
    FadeToNextExplanationPicture(scene);
  }
}
