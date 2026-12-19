/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTechniqueProblem ov004_021e5c2c_usa_SetUpMenuListLabel
#define ShowButtonStateAndPlaySound target_02037bd4
#define DrawCenteredTextPanel target_021de738
#define DrawCachedSpriteLabel target_021deb3c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/company.h"
extern "C" {
void ShowButtonStateAndPlaySound(CompanyScene *, CompanySprite *, int, int, int);
void DrawCenteredTextPanel(CompanyLabels *, int, int, const char *, int, int, int, int, int, int, int,
                     int, int, int),
    DrawCachedSpriteLabel(CompanyLabels *, int, CompanySprite *, const char *, int, int);
extern const int target_021ea6fc[];    /* per technique: the object picture's animation */
}

#define TARGET_MAIN_BG (GRAPHICS_MAIN_ENGINE | GRAPHICS_BG)
#define TARGET_MAIN_OBJ (GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ)
#define PANEL_FIRST_TILE 864

/* Shows technique `technique`'s problem on the main screen: the problem
 * text in a panel, the object picture (animation from
 * ShowTechniqueProblem_data_021ea6fc) and the object's label under it. */
extern "C" void ShowTechniqueProblem(CompanyScene *s, int technique) {
  DrawCenteredTextPanel(&s->labels, TARGET_MAIN_BG, PANEL_FIRST_TILE, s->techniqueProblems[technique], 3, 5, 25, 5,
                  12, 2, 0, 1, 1, 0);
  const char *label = s->techniqueObjects[technique];
  ShowButtonStateAndPlaySound(s, &s->problemSprites[COMPANY_PROBLEM_OBJECT], 0, target_021ea6fc[technique], 0);
  DrawCachedSpriteLabel(&s->labels, TARGET_MAIN_OBJ, &s->problemSprites[COMPANY_PROBLEM_OBJECT_NAME], label, 0, 2);
}
