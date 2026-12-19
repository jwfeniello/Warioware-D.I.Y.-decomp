/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpTechniqueExample ov004_021e605c_usa_SetUpMenuSlotLabel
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
/* per technique: the picture's animation, one more than the problem
 * room's object picture (ShowTechniqueProblem_data_021ea6fc). */
extern const int target_021ea77c[];
}

#define TARGET_MAIN_BG (GRAPHICS_MAIN_ENGINE | GRAPHICS_BG)
#define TARGET_MAIN_OBJ (GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ)
#define PANEL_FIRST_TILE 864
/* sprites22A10 (room 7): [0] the picture, [3] its label. */
#define EXAMPLE_PICTURE 0
#define EXAMPLE_LABEL 3

/* Sets up room 7 for technique `technique`: the game's name ("Game 01"
 * and so on) in a panel on the main screen, the picture (animation from
 * SetUpTechniqueExample_data_021ea77c) and the object's name ("Object 01") under it. */
extern "C" void SetUpTechniqueExample(CompanyScene *s, int technique) {
  DrawCenteredTextPanel(&s->labels, TARGET_MAIN_BG, PANEL_FIRST_TILE, s->gameNames[technique], 9, 7, 14, 2,
                  0, 14, 0, 2, 0, 0);
  const char *label = s->objectNames[technique];
  ShowButtonStateAndPlaySound(s, &s->sprites22A10[EXAMPLE_PICTURE], 0, target_021ea77c[technique], 0);
  DrawCachedSpriteLabel(&s->labels, TARGET_MAIN_OBJ, &s->sprites22A10[EXAMPLE_LABEL], label, 0, 2);
}
