typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/shop.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_display.h"

extern s32 GetThemeStageIndex();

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
