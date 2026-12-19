/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawStatPanelSales ov002_021eab08_usa_DisplayMenuRecordStats_v0
#define ClampInt_021eaaec target_021eaaec
#define SetSpritePosition_021e194c target_021e194c
#define DisplayMenuNumber target_021eb0c8
#define gSaveManager target_021a2d24
#define PositionNumberDisplayByDigits target_021eae08
#define gSaveManagerHigh target_021cad24
#define GetSlotSalesToday target_0202a540
#define GetSlotTotalSales target_0202a510
#define GetBuiltinSalesToday target_0202a558
#define GetBuiltinTotalSales target_0202a528
#define SetEntryAnimation target_02011960
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern u8 gSaveManager[];
/* gSaveManager + 0x28000 (wwdiy/save.h); `mode` is SaveManager.loadSource. */
struct SaveManagerLoadSource { u8 pad[0xb10]; int mode; };
extern SaveManagerLoadSource gSaveManagerHigh;
extern int gShopKind;
int GetSlotSalesToday(u8 *, int, int), GetSlotTotalSales(u8 *, int, int),
    GetBuiltinSalesToday(u8 *, int, int), GetBuiltinTotalSales(u8 *, int, int);
void ClampInt_021eaaec(int *, int, int), SetSpritePosition_021e194c(u8 *, short, short),
    DisplayMenuNumber(u8 *, u8 *, int, int), SetEntryAnimation(u8 *, int, int),
    PositionNumberDisplayByDigits(u8 *, u8 *, int);
}

/* statSprites[i] as a byte offset from the scene (0x11154 + i * 0x170);
 * the member form compiles differently. */
#define STAT_SPRITE(i) (self + 0x11154 + (i) * 368)
/* itemRanks[table][entry] (0x2E8B4 + table * 90) the same way. */
#define ITEM_RANK(table, entry) ((self + (entry))[0x2e8b4 + (table) * 90])
#define NO_RANK 255                      /* itemRanks: not ranked, shown as -1 */

/* The second page of the stat panel (flags2 bit 1) for the game shownEntry
 * of `save` (gSaveManager when null): the day's sales and their rank, the
 * total sales and their rank, probably (SaveRecord.salesToday / totalSales
 * and itemRanks[0] / [1] for a creation from a slot of the save,
 * salesTodayBuiltin / totalSalesBuiltin and itemRanks[2] / [3] for a built-in one;
 * SaveManager.loadSource 0 or 1). Sales are clamped to 0-999 and 0-9999,
 * ranks to -1-999. statSprites[1]-[3] and [4]-[6] hold the day's numbers
 * at y 48 and 59, [7]-[10] and [11]-[13] the totals at y 82 and 93, right
 * aligned at x 40; [14] and [15] (probably a "place" suffix) move with
 * the ranks' digit counts; [0] shows animation 1 (this page). */
extern "C" void DrawStatPanelSales(u8 *self, u8 *save) {
  ShopScene *scene = (ShopScene *)self;
  int daySales, dayRank, totalSales, totalRank;
  if (!save)
    save = gSaveManager;
  daySales = 0;
  totalSales = 0;
  dayRank = -1;
  totalRank = -1;
  int mode = gSaveManagerHigh.mode;
  int entry = scene->shownEntry;
  switch (mode) {
  case 0:
    daySales = GetSlotSalesToday(save, gShopKind, entry);
    { int value = ITEM_RANK(0, entry); dayRank = (value == NO_RANK ? -1 : value); }
    totalSales = GetSlotTotalSales(save, gShopKind, entry);
    { int value = ITEM_RANK(1, entry); totalRank = (value == NO_RANK ? -1 : value); }
    break;
  case 1:
    daySales = GetBuiltinSalesToday(save, gShopKind, entry);
    { int value = ITEM_RANK(2, entry); dayRank = (value == NO_RANK ? -1 : value); }
    totalSales = GetBuiltinTotalSales(save, gShopKind, entry);
    { int value = ITEM_RANK(3, entry); totalRank = (value == NO_RANK ? -1 : value); }
    break;
  }
  for (int i = 0; i < 3; i++)
    SetSpritePosition_021e194c(STAT_SPRITE(i + 1), 40 - (3 - (i + 1)) * 8, 48);
  for (int i = 0; i < 4; i++)
    SetSpritePosition_021e194c(STAT_SPRITE(i + 7), 40 - (4 - (i + 1)) * 8, 82);
  for (int i = 0; i < 3; i++) {
    short x = 40 - (2 - (i + 1)) * 8;
    SetSpritePosition_021e194c(STAT_SPRITE(i + 4), x, 59);
    SetSpritePosition_021e194c(STAT_SPRITE(i + 11), x, 93);
  }
  ClampInt_021eaaec(&daySales, 0, 999);
  ClampInt_021eaaec(&dayRank, -1, 999);
  ClampInt_021eaaec(&totalSales, 0, 9999);
  ClampInt_021eaaec(&totalRank, -1, 999);
  DisplayMenuNumber(self, STAT_SPRITE(1), 3, daySales);
  DisplayMenuNumber(self, STAT_SPRITE(4), 3, dayRank);
  DisplayMenuNumber(self, STAT_SPRITE(7), 4, totalSales);
  DisplayMenuNumber(self, STAT_SPRITE(11), 3, totalRank);
  PositionNumberDisplayByDigits(self, STAT_SPRITE(14), dayRank);
  PositionNumberDisplayByDigits(self, STAT_SPRITE(15), totalRank);
  SetEntryAnimation(STAT_SPRITE(0), 0, 1);
}
