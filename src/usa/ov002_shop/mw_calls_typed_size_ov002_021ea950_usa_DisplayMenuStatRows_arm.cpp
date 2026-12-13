/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawStatPanelScores ov002_021ea950_usa_DisplayMenuStatRows
#define gSaveManager target_021a2d24
#define GetMenuStatPrimary target_0202a610
#define GetMenuStatSecondary target_0202a64c
#define ClampInt_021eaaec target_021eaaec
#define gSaveManagerHigh target_021cad24
#define gShopStatRowY target_021ed268
#define SetSpritePosition_021e194c target_021e194c
#define DisplayMenuNumber target_021eb0c8
#define SetEntryAnimation target_02011960
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern u8 gSaveManager[];
/* gSaveManager + 0x28000 (wwdiy/save.h); + 0xB10 is SaveManager.loadSource,
 * which SaveManagerHigh does not name. */
extern u8 gSaveManagerHigh[];
/* data_ov002_021ed268: the y of the three rows, {55, 71, 87}. */
extern short gShopStatRowY[];
int GetMenuStatPrimary(u8 *, int, int, int), GetMenuStatSecondary(u8 *, int, int, int);
void ClampInt_021eaaec(int *, int, int), SetSpritePosition_021e194c(MenuSprite *, short, short),
    DisplayMenuNumber(ShopScene *, MenuSprite *, int, int), SetEntryAnimation(MenuSprite *, int, int);
}

#define STAT_ROWS 3
#define STAT_DIGITS 3

/* The first page of the stat panel for the game shownEntry of `save`
 * (gSaveManager when null): three numbers, clamped to 0-999, from
 * GetMenuStatPrimary when the creation was loaded from a slot of the save
 * (SaveManager.loadSource 0) or GetMenuStatSecondary for a built-in one
 * (1), else 0 (probably the three best scores, SaveRecord.menuStatPrimary /
 * Secondary). Row r is drawn with statSprites[1 + 3r]-[3 + 3r], right
 * aligned at x 40, and statSprites[0] shows animation 0 (this page). */
extern "C" void DrawStatPanelScores(ShopScene *scene, u8 *save) {
  int values[STAT_ROWS];
  if (!save)
    save = gSaveManager;
  int entry = scene->shownEntry;
  switch (*(int *)(gSaveManagerHigh + 0xb10)) {
  case 0:
    for (int i = 0; i < STAT_ROWS; i++) {
      values[i] = GetMenuStatPrimary(save, 0, entry, i);
      ClampInt_021eaaec(&values[i], 0, 999);
    }
    break;
  case 1:
    for (int i = 0; i < STAT_ROWS; i++) {
      values[i] = GetMenuStatSecondary(save, 0, entry, i);
      ClampInt_021eaaec(&values[i], 0, 999);
    }
    break;
  default:
    for (int i = 0; i < STAT_ROWS; i++)
      values[i] = 0;
    break;
  }
  int first;
  int i;
  short y;
  for (int row = 0; row < STAT_ROWS; row++) {
    y = gShopStatRowY[row];
    first = row * STAT_DIGITS + 1;
    for (i = 0; i < STAT_DIGITS; i++) {
      SetSpritePosition_021e194c(&scene->statSprites[first + i], (short)(40 - (3 - (i + 1)) * 8), y);
    }
    DisplayMenuNumber(scene, &scene->statSprites[first], 3, values[row]);
  }
  SetEntryAnimation(&scene->statSprites[0], 0, 0);
}
