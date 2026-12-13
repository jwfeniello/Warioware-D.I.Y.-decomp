/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTechniqueDetails ov004_021e5928_usa_ShowMenuPageLabel
#define SetControlVisibility target_0200ea20
#define ShowNumberSprites target_021e4eb4
#define DrawCenteredTextPanel target_021de738
#define DrawCenteredLabel target_021dea48
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/company.h"
extern "C" {
void SetControlVisibility(CompanySprite *, int);
void DrawCenteredTextPanel(CompanyLabels *, int, int, const char *, int, int, int, int, int, int, int,
                     int, int, int),
    DrawCenteredLabel(CompanyLabels *, int, const char *);
void ShowNumberSprites(CompanyScene *, CompanySprite *, int, int, int);
}

#define TARGET_SUB_BG1 (GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 1)
#define PANEL_FIRST_TILE 896

/* Shows technique `technique` on the sub screen: in the dojo and problem
 * rooms its two-digit number (dojoSprites[68]-[69] or problemSprites[0]-
 * [1]), then its name in the centred label and its goal in a text
 * panel. */
extern "C" void ShowTechniqueDetails(CompanyScene *s, int room, int technique) {
  switch (room) {
  case COMPANY_ROOM_DOJO:
    SetControlVisibility(&s->dojoSprites[COMPANY_DOJO_NUMBER], 1);
    SetControlVisibility(&s->dojoSprites[COMPANY_DOJO_NUMBER + 1], 1);
    ShowNumberSprites(s, &s->dojoSprites[COMPANY_DOJO_NUMBER], technique + 1, 1, 1);
    break;
  case COMPANY_ROOM_PROBLEM:
    SetControlVisibility(&s->problemSprites[COMPANY_PROBLEM_NUMBER], 1);
    SetControlVisibility(&s->problemSprites[COMPANY_PROBLEM_NUMBER + 1], 1);
    ShowNumberSprites(s, &s->problemSprites[COMPANY_PROBLEM_NUMBER], technique + 1, 1, 1);
    break;
  }
  DrawCenteredLabel(&s->labels, TARGET_SUB_BG1, s->techniqueNames[technique]);
  DrawCenteredTextPanel(&s->labels, TARGET_SUB_BG1, PANEL_FIRST_TILE, s->techniqueGoals[technique], 6, 12, 20, 5,
                  12, 2, 0, 4, 0, 0);
}
