/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawSalesRanking ov002_021e8550_usa_Function
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define GetDateTimeFields target_0200131c
#define DrawDateDigits target_021e8bb0
#define DrawRankingNames target_021e8d14
#define GetRankingEntry target_021eb42c
#define LookupAndDrawResource target_021e8b3c
#define gSaveManager target_021a2d24
/* NAMES END */
typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16;
#include "wwdiy/shop.h"
#include "wwdiy/save.h"

/* Two dates as GetDateTimeFields fills them; the field order is the
 * order of the retail stack frame. */
struct ShopDateRange { int weekday1, day1, month1, year1, weekday0, day0, month0, year0; };
extern "C" {
ShopRankEntry *GetRankingEntry(ShopScene *, int, int, int);
void SetControlVisibility(void *, int);
void SetEntryAnimation(void *, int, int);
void LookupAndDrawResource(ShopScene *, u16, MenuSprite *, const short *);
void DrawDateDigits(ShopScene *, int, int, int, MenuSprite *, const short *);
void GetDateTimeFields(u16, int *, int *, int *, int *);
void DrawRankingNames(ShopScene *);
extern int gShopShelfPage;
extern int gShopEntryTab;
extern SaveManager gSaveManager;
extern const short gShopDayDigitX[], gShopWeekStartDigitX[], gShopWeekEndDigitX[],
    gShopLongWeekStartDigitX[], gShopLongWeekEndDigitX[];
}

/* The date sprites of the sales ranking, tabSprites[8]-[24]: [8] the
 * caption (animation: the period, frame: whether the dates span two
 * years), [9] and [10] the first date's separators, [11]-[16] its digits,
 * [17] and [18] the second date's separators, [19]-[24] its digits. */
#define RANKING_CAPTION 8
#define RANKING_SEPARATOR1 9
#define RANKING_SEPARATOR2 10
#define RANKING_DATE 11
#define RANKING_SEPARATOR3 17
#define RANKING_SEPARATOR4 18
#define RANKING_DATE2 19
#define RANKING_LAST 24
#define NO_YEAR 99                       /* drawn as 12/31/99 before the first day */

/* Draws the sales ranking of gShopShelfPage (enum ShopRankingList) and
 * gShopEntryTab (enum ShopRankingPeriod). For each of the 10 ranks
 * entrySprites[rank] shows the entry's group (own or built-in) and
 * entrySprites[10 + rank] its place, the same as the rank above for an
 * equal value; an empty rank is locked and shows animation 2, 1 or 0 for
 * the lists all, built-in and own. Then the dates (digit x positions from
 * the tables gShop*DigitX): for the daily ranking the day before
 * SaveRecord.saveDay (12/31/99 on day 0), for the weekly ranking the week
 * before the one of saveDay (probably Monday to Sunday), with a wider
 * layout when the two dates are in different years; none for the third
 * period. Last it draws the entries' names (DrawRankingNames). */
extern "C" void DrawSalesRanking(ShopScene *scene)
{
    u8 place = 0;
    u16 previous = 0;
    int builtinList = gShopShelfPage == SHOP_RANKING_BUILTIN ? 1 : 0;
    for (int rank = 0; rank < SHOP_RANKS; rank++) {
        /* The entry as bytes: group at 0, index at 1, value at 2. */
        u8 *entry = (u8 *)GetRankingEntry(scene, gShopShelfPage, gShopEntryTab, rank);
        int number = rank + SHOP_RANKING_NUMBERS;
        if (entry == 0 || (s8)entry[1] == -1) {
            MenuSprite *icon = &scene->entrySprites[rank];
            SetControlVisibility(icon, 1);
            SetEntryAnimation(icon, gShopShelfPage == SHOP_RANKING_ALL ? 2 : builtinList, 0);
            icon->flags |= SCENE_CONTROL_LOCKED;
            SetControlVisibility(&scene->entrySprites[number], 0);
        } else {
            MenuSprite *icon = &scene->entrySprites[rank];
            SetControlVisibility(icon, 1);
            SetEntryAnimation(icon, (s8)entry[0], 0);
            icon->flags &= ~SCENE_CONTROL_LOCKED;
            u16 value = *(u16 *)(entry + 2);
            if (value != previous) { previous = value; place = (u8)rank; }
            SetControlVisibility(&scene->entrySprites[number], 1);
            SetEntryAnimation(&scene->entrySprites[number], 0, place);
        }
    }
    int k;
    u16 today = gSaveManager.record.saveDay;
    int twoYears = 0;
    for (k = RANKING_SEPARATOR1; k <= RANKING_LAST; k++) SetControlVisibility(&scene->tabSprites[k], 0);
    switch (gShopEntryTab) {
    case SHOP_RANKING_DAY: {
        if (today != 0) {
            LookupAndDrawResource(scene, (u16)(today - 1), &scene->tabSprites[RANKING_DATE], gShopDayDigitX);
            SetEntryAnimation(&scene->tabSprites[RANKING_SEPARATOR1], 0, 2);
            SetEntryAnimation(&scene->tabSprites[RANKING_SEPARATOR2], 0, 0);
        } else {
            DrawDateDigits(scene, NO_YEAR, 12, 31, &scene->tabSprites[RANKING_DATE], gShopDayDigitX);
            SetEntryAnimation(&scene->tabSprites[RANKING_SEPARATOR1], 0, 1);
            SetEntryAnimation(&scene->tabSprites[RANKING_SEPARATOR2], 0, 9);
        }
        SetControlVisibility(&scene->tabSprites[RANKING_SEPARATOR1], 1);
        scene->tabSprites[RANKING_SEPARATOR1].x = 118;
        SetControlVisibility(&scene->tabSprites[RANKING_SEPARATOR2], 1);
        scene->tabSprites[RANKING_SEPARATOR2].x = 122;
        break;
    }
    case SHOP_RANKING_WEEK: {
        ShopDateRange t;
        t.year0 = 0; t.month0 = 1; t.day0 = 1; t.weekday0 = 0;
        t.year1 = 0; t.weekday1 = 0; t.month1 = 1; t.day1 = 1;
        GetDateTimeFields(today, &t.year0, &t.month0, &t.day0, &t.weekday0);
        int weekday = t.weekday0;
        /* The last day of the week before (weekday 0 counts as 7). */
        int last = today - (weekday == 0 ? 7 : weekday);
        if (last - 6 >= 0 && last >= 0) {
            GetDateTimeFields((u16)(last - 6), &t.year0, &t.month0, &t.day0, &t.weekday0);
            GetDateTimeFields((u16)last, &t.year1, &t.month1, &t.day1, &t.weekday1);
            twoYears = t.year0 != t.year1;
            SetEntryAnimation(&scene->tabSprites[RANKING_SEPARATOR1], 0, 2);
            SetEntryAnimation(&scene->tabSprites[RANKING_SEPARATOR2], 0, 0);
        } else {
            /* The week starts before day 0: those dates count back from
             * 12/31/99. */
            if (last >= 0) {
                GetDateTimeFields((u16)last, &t.year1, &t.month1, &t.day1, &t.weekday1);
                t.year0 = t.year1 + 0x63;
                t.month0 = t.month1 + 0xb;
                t.day0 = t.day1 + 0x19;
                twoYears = 1;
            } else {
                t.year1 = t.year0 + 0x63;
                t.month1 = t.month0 + 0xb;
                t.day1 = t.day0 + 0x1f - (weekday == 0 ? 7 : weekday);
                t.year0 = t.year1;
                t.month0 = t.month1;
                t.day0 = t.day1 - 6;
            }
            SetEntryAnimation(&scene->tabSprites[RANKING_SEPARATOR1], 0, 1);
            SetEntryAnimation(&scene->tabSprites[RANKING_SEPARATOR2], 0, 9);
        }
        SetEntryAnimation(&scene->tabSprites[RANKING_SEPARATOR3], 0, 2);
        SetEntryAnimation(&scene->tabSprites[RANKING_SEPARATOR4], 0, 0);
        if (!twoYears) {
            DrawDateDigits(scene, t.year0, t.month0, t.day0, &scene->tabSprites[RANKING_DATE], gShopWeekStartDigitX);
            DrawDateDigits(scene, t.year1, t.month1, t.day1, &scene->tabSprites[RANKING_DATE2], gShopWeekEndDigitX);
            /* The second date's year digits are hidden. */
            SetControlVisibility(&scene->tabSprites[RANKING_DATE2], 0);
            SetControlVisibility(&scene->tabSprites[RANKING_DATE2 + 1], 0);
            SetControlVisibility(&scene->tabSprites[RANKING_SEPARATOR1], 1);
            scene->tabSprites[RANKING_SEPARATOR1].x = 0x60;
            SetControlVisibility(&scene->tabSprites[RANKING_SEPARATOR2], 1);
            scene->tabSprites[RANKING_SEPARATOR2].x = 0x64;
        } else {
            DrawDateDigits(scene, t.year0, t.month0, t.day0, &scene->tabSprites[RANKING_DATE], gShopLongWeekStartDigitX);
            DrawDateDigits(scene, t.year1, t.month1, t.day1, &scene->tabSprites[RANKING_DATE2], gShopLongWeekEndDigitX);
            SetControlVisibility(&scene->tabSprites[RANKING_SEPARATOR1], 1);
            scene->tabSprites[RANKING_SEPARATOR1].x = 0x6a;
            SetControlVisibility(&scene->tabSprites[RANKING_SEPARATOR2], 1);
            scene->tabSprites[RANKING_SEPARATOR2].x = 0x6e;
            SetControlVisibility(&scene->tabSprites[RANKING_SEPARATOR3], 1);
            scene->tabSprites[RANKING_SEPARATOR3].x = 0xab;
            SetControlVisibility(&scene->tabSprites[RANKING_SEPARATOR4], 1);
            scene->tabSprites[RANKING_SEPARATOR4].x = 0xaf;
        }
        break;
    }
    case SHOP_RANKING_TOTAL:
        break;
    }
    SetEntryAnimation(&scene->tabSprites[RANKING_CAPTION], gShopEntryTab, twoYears);
    DrawRankingNames(scene);
}
