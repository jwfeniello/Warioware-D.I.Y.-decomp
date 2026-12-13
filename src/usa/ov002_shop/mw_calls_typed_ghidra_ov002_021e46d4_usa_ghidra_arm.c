/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplyStageTheme ov002_021e46d4_usa_ghidra
#define GetThemeStageIndex target_021ec6dc
#define SetEntryAnimation target_02011960
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern s32 GetThemeStageIndex();
extern s32 gShopSlot;
extern u8 gSaveStageThemes[];
extern void SetEntryAnimation();

/* First button of the "Change Design" window (step 91): takes the theme
 * the marker dialogSprites[5] was left on (its id), shows it on
 * plateSprites[2] and stores it as the Shuffle stage's theme in the save
 * (gSaveStageThemes[gShopSlot - 9]). */
void ApplyStageTheme(ShopScene *scene)
{
  u8 theme;
  int index;

  index = GetThemeStageIndex(scene, gShopSlot);
  theme = scene->dialogSprites[5].id;
  SetEntryAnimation(&scene->plateSprites[2], 0, (unsigned int)theme);
  gSaveStageThemes[index] = theme;
  return;
}
