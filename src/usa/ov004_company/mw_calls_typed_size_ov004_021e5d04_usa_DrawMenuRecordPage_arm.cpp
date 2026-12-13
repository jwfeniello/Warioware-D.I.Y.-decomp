/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawHintPage ov004_021e5d04_usa_DrawMenuRecordPage
#define CopyTilemapRectangle target_0200906c
#define gTechniquePageCounts target_021ea6dc
#define DrawCenteredTextPanel target_021de738
#define ShowNumberSprites target_021e4eb4
#define gBgLayers target_021a0ad0
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/company.h"
extern "C" {
extern short gCompanyEntry;
extern const u8 gTechniquePageCounts[];     /* hint pages per technique */
void DrawCenteredTextPanel(CompanyLabels *, int, int, const char *, int, int, int, int, int, int, int,
                     int, int, int);
void ShowNumberSprites(CompanyScene *, CompanySprite *, int, int, int);
void CopyTilemapRectangle(BgLayer *, int, int, int, int, CompanyTilemap *, int, int);
}

#define TARGET_MAIN_BG2 (GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 2)
/* The hint pages lie side by side on a 64-tile-wide BG0, two pages to a
 * screen width: even pages at x 0 (text from character 32, x 2), odd
 * pages at x 32 (text from character 480, x 34). */
#define PAGE_W 32
#define PAGE_H 24
#define FRAME_FIRST 1              /* tilemaps3074[1]-[3]: first, middle, last page */
#define FRAME_MIDDLE 2
#define FRAME_LAST 3

/* Draws hint page `page` of technique `technique`: the page number, the
 * page frame (first, middle or last) and the hint text, then enables the
 * page buttons: "next" unless on the last page, "done" on it, "previous"
 * unless on the first. The buttons test hintPage and gCompanyEntry. */
extern "C" void DrawHintPage(CompanyScene *s, short technique,
                                                      short page) {
  BgLayer *banks = gBgLayers;
  ShowNumberSprites(s, &s->hintSprites[COMPANY_HINT_NUMBER], s->hintPage + 1, 0, 1);
  if (page % 2 == 0) {
    if (page == 0)
      CopyTilemapRectangle(banks, 0, 0, PAGE_W, PAGE_H, &s->tilemaps3074[FRAME_FIRST], 0, 0);
    else if (page == gTechniquePageCounts[technique] - 1)
      CopyTilemapRectangle(banks, 0, 0, PAGE_W, PAGE_H, &s->tilemaps3074[FRAME_LAST], 0, 0);
    else
      CopyTilemapRectangle(banks, 0, 0, PAGE_W, PAGE_H, &s->tilemaps3074[FRAME_MIDDLE], 0, 0);
    DrawCenteredTextPanel(&s->labels, TARGET_MAIN_BG2, 32, s->techniqueHints[technique][page],
                    2, 3, 28, 16, 12, 2, 0, 1, 0, 1);
  } else {
    if (page == gTechniquePageCounts[technique] - 1)
      CopyTilemapRectangle(banks, PAGE_W, 0, PAGE_W, PAGE_H, &s->tilemaps3074[FRAME_LAST], 0, 0);
    else
      CopyTilemapRectangle(banks, PAGE_W, 0, PAGE_W, PAGE_H, &s->tilemaps3074[FRAME_MIDDLE], 0, 0);
    DrawCenteredTextPanel(&s->labels, TARGET_MAIN_BG2, 480, s->techniqueHints[technique][page],
                    34, 3, 28, 16, 12, 2, 0, 1, 1, 1);
  }
  if (s->hintPage >= gTechniquePageCounts[gCompanyEntry] - 1) {
    s->hintSprites[COMPANY_HINT_DONE].enabled = 1;
    s->hintSprites[COMPANY_HINT_NEXT].enabled = 0;
  } else {
    s->hintSprites[COMPANY_HINT_DONE].enabled = 0;
    s->hintSprites[COMPANY_HINT_NEXT].enabled = 1;
  }
  if (s->hintPage == 0)
    s->hintSprites[COMPANY_HINT_PREVIOUS].enabled = 0;
  else
    s->hintSprites[COMPANY_HINT_PREVIOUS].enabled = 1;
}
