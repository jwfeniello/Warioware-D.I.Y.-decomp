/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawStepRows ov004_021e5214_usa_DrawMenuRecordListRows
#define DrawCachedRowLabel target_021de8ec
#define SetControlVisibility target_0200ea20
#define ShowNumberSprites target_021e4eb4
#define CopyTilemapRectangle target_0200906c
#define gBgLayers target_021a0ad0
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/company.h"
extern "C" {
extern u8 gCompanyLesson;
void SetControlVisibility(CompanySprite *, int);
void ShowNumberSprites(CompanyScene *, CompanySprite *, int, int, int);
void CopyTilemapRectangle(BgLayer *, int, int, int, int, CompanyTilemap *, int, int),
    DrawCachedRowLabel(CompanyLabels *, int, int, const char *, int, int, int, int);
}

/* Main BG (GRAPHICS_MAIN_ENGINE | GRAPHICS_BG) and the row label layout:
 * palette 8, fill 4, at x 6 and y 5 + 4 * row. */
#define TARGET_MAIN_BG (GRAPHICS_MAIN_ENGINE | GRAPHICS_BG)
#define ROW_PALETTE 8
#define ROW_FILL 4
#define ROW_X 6
#define ROW_Y 5
#define ROW_PITCH 4

/* Draws the step list of lesson gCompanyLesson from step `first`: six
 * bands of BG0 (rows -1 to 4) from stepTilemaps[2], the top half of the
 * row tilemap for rows with a step (up to the last cleared one) and the
 * bottom half (empty) below; the four visible rows also show the step
 * number and title, or are hidden. */
extern "C" void DrawStepRows(CompanyScene *s, int first) {
  s->unknown2B4C = 3;
  u8 lesson = gCompanyLesson;
  int last = 0;
  switch (lesson) {
  case 2:
    last = s->lessonProgress[2] - 1;
    break;
  case 0:
    last = s->lessonProgress[0] - 1;
    break;
  case 1:
    last = s->lessonProgress[1] - 1;
    break;
  }
  s->stepRowsLeft = last - first;
  for (int row = -1; row <= 4; ++row) {
    if (s->stepRowsLeft >= row) {
      unsigned height = (unsigned)(s->stepTilemaps[2].height) >> 1;
      CopyTilemapRectangle(gBgLayers, 0, (row + 1) * height,
                      s->stepTilemaps[2].width, height, &s->stepTilemaps[2], 0,
                      0);
      if (row >= 0 && row < COMPANY_STEP_ROWS) {
        SetControlVisibility(&s->stepSprites[COMPANY_STEP_ROW + row], 1);
        ShowNumberSprites(s, &s->stepSprites[COMPANY_STEP_NUMBER + row], first + row + 1, 0,
                        1);
        switch (lesson) {
        case 0:
          DrawCachedRowLabel(&s->labels, TARGET_MAIN_BG, (u8)row,
                          s->lesson0Steps[first + row], ROW_PALETTE, ROW_FILL, ROW_X,
                          row * ROW_PITCH + ROW_Y);
          break;
        case 1:
          DrawCachedRowLabel(&s->labels, TARGET_MAIN_BG, (u8)row,
                          s->lesson1Steps[first + row], ROW_PALETTE, ROW_FILL, ROW_X,
                          row * ROW_PITCH + ROW_Y);
          break;
        case 2:
          DrawCachedRowLabel(&s->labels, TARGET_MAIN_BG, (u8)row,
                          s->lesson2Steps[first + row], ROW_PALETTE, ROW_FILL, ROW_X,
                          row * ROW_PITCH + ROW_Y);
          break;
        }
      }
    } else {
      unsigned height = (unsigned)(s->stepTilemaps[2].height) >> 1;
      CopyTilemapRectangle(gBgLayers, 0, (row + 1) * height,
                      s->stepTilemaps[2].width, height, &s->stepTilemaps[2], 0,
                      height);
      if (row >= 0 && row < COMPANY_STEP_ROWS) {
        SetControlVisibility(&s->stepSprites[COMPANY_STEP_ROW + row], 0);
        ShowNumberSprites(s, &s->stepSprites[COMPANY_STEP_NUMBER + row], first + row + 1, 0,
                        0);
      }
    }
  }
}
