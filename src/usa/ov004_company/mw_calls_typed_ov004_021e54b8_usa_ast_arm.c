/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowLessonDetails ov004_021e54b8_usa_ast
#define CopyTilemapRectangle target_0200906c
#define DrawCenteredTextPanel target_021de738
#define DrawCachedSpriteLabel target_021deb3c
#define gSubBg1 target_021a0b34
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/company.h"

/* Declared without parameters, as the matched code was built. */
extern void CopyTilemapRectangle();
extern void DrawCenteredTextPanel();
extern void DrawCachedSpriteLabel();

#define TARGET_SUB_BG1 (GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 1)
#define TARGET_SUB_OBJ (GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ)
/* lessonTilemaps[1] holds one 31 x 13-tile panel per lesson, stacked. */
#define PANEL_W 0x1F
#define PANEL_H 0xD
#define PANEL_FIRST_TILE 896

/* Shows game lesson `lesson` on the sub screen: its panel from
 * lessonTilemaps[1] on sub BG1, its title on lessonSprites[3] and its
 * description in a text panel. */
void ShowLessonDetails(CompanyScene *scene, unsigned char lesson)
{
  int index;
  index = lesson;
  CopyTilemapRectangle(&gSubBg1, 0, 0, PANEL_W, PANEL_H, &scene->lessonTilemaps[1], 0, PANEL_H * lesson);
  DrawCachedSpriteLabel(&scene->labels, TARGET_SUB_OBJ, &scene->lessonSprites[COMPANY_LESSON_TITLE],
                        scene->lessonTitles[index], 0, 1);
  DrawCenteredTextPanel(&scene->labels, TARGET_SUB_BG1, PANEL_FIRST_TILE,
                        scene->lessonDescriptions[index], 14, 5, 16, 7, 0, 14, 0, 2, 0, 0);
}
