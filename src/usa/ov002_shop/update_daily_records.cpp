#include "wwdiy/save.h"
#include "wwdiy/save_access.h"

/* One value for the games on the player's shelves and one for the built-in
 * games. */
struct SalesGroups {
    int values[2];
    int operator[](int group) const { return values[group]; }
};
/* The constants that the compiler collected from this source file's
 * functions. UpdateDailyRecords has two of them: its local tables
 * `sources` {0, 1} and `counts` {90, 90}. */
struct ShopConstants {
    int others[9];
    SalesGroups salesSources;
    int others2C[6];
    SalesGroups salesCounts;
};

extern "C" {
unsigned GetLatestDate(void);
int IsTutorialScriptDone(u8 *script);
void GetDateTimeFields(int day, unsigned *year, unsigned *month, unsigned *monthDay, unsigned *weekday);
/* Loads creation `slot` of `kind` into `creation` (source 0 a shelf slot, 1 a
 * built-in game); 0 when there is none. */
int LoadCreationHeader(SaveManager *save, CreationHeader *creation, int kind, int source, int slot);
int IsCreationFromThisSave(SaveRecord *save, CreationHeader *creation, int ownOnly);
u8 RollDailyGameSales(CreationHeader *game, int unused, int age);
void ClampInt_021eaaec(int *value, int min, int max);
void SetSaveFlag(SaveManager *save, int bit, int value);
int GetItemStatus(SaveRecord *save, int kind, int item);
void SetItemStatus(SaveRecord *save, int kind, int item, int status);
void SetItemObtainedDay(SaveRecord *save, int kind, int item, int day);

extern u8 gTutorialScript[];
extern const ShopConstants gShopConstants;
extern const int gGameSalesMedals[6];        /* copies of one game for medals 30-35: 50, 100, 200, 300, 400, 500 */
extern const unsigned gBrandSalesMedals[7];  /* copies of the brand for medals 23-29: 100, 300, 500, 1000, ... 4000 */
}

#define SALES_OWN 0                              /* the group of the player's shelves */
#define SALES_GROUPS 2
#define SALES_MAX 9999
#define BRAND_SALES_MAX 999999
#define SALES_WEEKS 12
/* A game's days are rolled up to this many days after it was added. */
#define SALES_DAYS ((SALES_WEEKS + 2) * 7)

#define MEDAL_BRAND_SALES 23                     /* 23-29 "Software from your brand has sold 100+ copies." */
#define BRAND_SALES_MEDALS 7
#define MEDAL_GAME_SALES 30                      /* 30-35 "Your game ... has sold 50+ copies." */
#define CHARACTER_STAGES 5                       /* Mona, Jimmy T., Ashley, Orbulon, 9-Volt */
#define STAGE_LAST_ITEM 90                       /* + stage: the stage's boss game */

/* The creation being looked at. */
#define WORK_CREATION ((CreationHeader *)gSaveManager.workBuffers[0])

#pragma always_inline on
/* A day number. */
struct SaveDay {
    int value;
    SaveDay(int day) : value(day) {}
    operator int() const { return value; }
};

static inline unsigned Limit(unsigned count, unsigned most) { return count > most ? most : count; }
static inline bool HasMedal(SaveRecord *save, int medal) { return save->medalState[medal] != 0; }
static inline void EarnMedal(SaveRecord *save, int medal) { save->medalState[medal] = 1; }
static inline const u8 *TitleOf(CreationHeader *creation) {
    creation->title[SAVE_GAME_NAME_BYTES - 1] = 0;
    return creation->title;
}
static inline void CopyTitle(u8 *to, const u8 *title) {
    if (title != 0)
        for (int i = 0; i < SAVE_GAME_NAME_BYTES; i++)
            *to++ = *title++;
}

/* The shop's daily round: does what happened on every day since the last
 * save (SaveRecord.saveDay). Returns 0 if no day has passed, else 1. Once
 * the tutorial script is done:
 *
 * - sales: for each game on the player's shelves and each built-in game,
 *   rolls the sales of every day up to today (RollDailyGameSales, for the
 *   12 weeks after it was added) and adds them to the save's tables: by day,
 *   by week since release, by calendar week and in total. What the player's
 *   own creations sell also counts for the brand;
 * - medals: 30-35 for the first own game to sell more than 50 ... 500
 *   copies (the save keeps its title), 23-29 for the brand's total;
 * - new games: when a character's stage has been opened and the next one is
 *   still locked, the next character's 18 games and boss game arrive (with
 *   status ITEM_ARRIVED, which the play scene turns into ITEM_OBTAINED when the
 *   game is first played) and the shop gets a notice, one stage a day;
 * - new comics: the next built-in comic of each row of 18 goes on sale, one
 *   a day per row. */
extern "C" int UpdateDailyRecords(void)
{
    SaveRecord *save = &gSaveManager.record;
    int last = save->saveDay;
    SaveDay today(GetLatestDate());
    if (last >= today)
        return 0;

    if (IsTutorialScriptDone(gTutorialScript)) {
        const SalesGroups sources = gShopConstants.salesSources;
        const SalesGroups counts = gShopConstants.salesCounts;
        /* The sales tables come in pairs, the player's games first. */
        u16 *unused[SALES_GROUPS] = {save->unknown0ab4, save->unknown0b6a};
        u16 *total[SALES_GROUPS] = {save->totalSales, save->totalSalesBuiltin};
        u16 *lastDay[SALES_GROUPS] = {save->salesToday, save->salesTodayBuiltin};
        u16 *yesterday[SALES_GROUPS] = {save->salesYesterday, save->salesYesterdayBuiltin};
        u16 *weekly[SALES_GROUPS] = {save->weeklySales[0], save->weeklySalesBuiltin[0]};
        u16 *lastWeek[SALES_GROUPS] = {save->salesLastWeek, save->salesLastWeekBuiltin};
        u16 *thisWeek[SALES_GROUPS] = {save->salesThisWeek, save->salesThisWeekBuiltin};
        unsigned year = 0, month = 1, monthDay = 1, weekday = 0;
        GetDateTimeFields((u16)last, &year, &month, &monthDay, &weekday);
        /* Both as day number % 7. */
        int weekEnd = (last + (7 - weekday)) % 7;
        int lastDayOfWeek = last % 7;

        int medal = 0;
        for (int group = 0; group < SALES_GROUPS; group++) {
            for (int slot = 0; slot < counts[group]; slot++) {
                if (LoadCreationHeader(&gSaveManager, WORK_CREATION, SAVE_KIND_GAME, sources[group], slot) == 0)
                    continue;
                u16 *weeks = weekly[group] + slot * SALES_WEEKS;
                bool isOwn = group == SALES_OWN && IsCreationFromThisSave(save, WORK_CREATION, 1)
                    && WORK_CREATION->origin == CREATION_OWN;
                bool rolled = false;
                int addedDay = sources[group] == 0 ? WORK_CREATION->addedDay
                                                   : save->obtainedDay[SAVE_KIND_GAME][slot];
                int age = last - addedDay;
                int week = age / 7;
                int dayOfGameWeek = age - week * 7;
                int dayOfWeek = lastDayOfWeek;
                int end = addedDay + SALES_DAYS;
                ClampInt_021eaaec(&end, 0, today);
                if (week < 0)
                    week = 0;
                if (dayOfGameWeek < 0)
                    dayOfGameWeek = 0;
                for (int day = last; day < end; day++) {
                    if (day < addedDay)
                        continue;
                    bool isWeekEnd = dayOfWeek == weekEnd;
                    unsigned sold = 0;
                    if (week < SALES_WEEKS) {
                        sold = RollDailyGameSales(WORK_CREATION, unused[group][slot], age);
                        if (isOwn) {
                            save->brandCopiesSold += sold;
                            if (save->brandCopiesSold > BRAND_SALES_MAX)
                                save->brandCopiesSold = BRAND_SALES_MAX;
                        }
                        weeks[week] = Limit(sold + weeks[week], SALES_MAX);
                    }
                    yesterday[group][slot] = lastDay[group][slot];
                    lastDay[group][slot] = sold;
                    thisWeek[group][slot] = Limit(sold + thisWeek[group][slot], SALES_MAX);
                    total[group][slot] = Limit(sold + total[group][slot], SALES_MAX);
                    if (isWeekEnd) {
                        lastWeek[group][slot] = thisWeek[group][slot];
                        thisWeek[group][slot] = 0;
                    }
                    age++;
                    dayOfGameWeek++;
                    if (dayOfGameWeek == 7) {
                        dayOfGameWeek = 0;
                        week++;
                    }
                    dayOfWeek++;
                    if (dayOfWeek == 7)
                        dayOfWeek = 0;
                    rolled = true;
                }
                /* The last of the six game sales medals is earned. */
                if (HasMedal(save, MEDAL_GAME_SALES + SAVE_MEDAL_GAME_NAMES - 1))
                    continue;
                if (rolled && isOwn) {
                    for (; medal < SAVE_MEDAL_GAME_NAMES; medal++) {
                        if (!HasMedal(save, medal + MEDAL_GAME_SALES)) {
                            if (total[group][slot] <= gGameSalesMedals[medal])
                                break;
                            EarnMedal(save, medal + MEDAL_GAME_SALES);
                            CopyTitle(save->medalGameNames[medal], TitleOf(WORK_CREATION));
                        }
                    }
                }
            }
        }

        for (int i = 0; i < BRAND_SALES_MEDALS; i++) {
            if (!HasMedal(save, i + MEDAL_BRAND_SALES) && save->brandCopiesSold > gBrandSalesMedals[i])
                EarnMedal(save, i + MEDAL_BRAND_SALES);
        }

        for (int i = 0; i < CHARACTER_STAGES - 1; i++) {
            if (save->stageState[i] != 0 && save->stageState[i + 1] == 0) {
                int stage = i + 1;
                int first = stage * SAVE_ITEM_ROW;
                SetSaveFlag((SaveManager *)save, stage + 2, 1);   /* "We just got in Jimmy T. games!" ... */
                for (int item = first; item < first + SAVE_ITEM_ROW; item++) {
                    if (GetItemStatus(&gSaveManager.record, SAVE_KIND_GAME, item) == ITEM_NONE)
                        SetItemStatus(&gSaveManager.record, SAVE_KIND_GAME, item, ITEM_ARRIVED);
                }
                if (GetItemStatus(&gSaveManager.record, SAVE_KIND_GAME, stage + STAGE_LAST_ITEM) == ITEM_NONE)
                    SetItemStatus(&gSaveManager.record, SAVE_KIND_GAME, stage + STAGE_LAST_ITEM, ITEM_ARRIVED);
                break;
            }
        }

        for (int i = 0; i < SAVE_ITEM_ROW - 1; i++) {
            if (GetItemStatus(save, SAVE_KIND_COMIC, i) != ITEM_NONE
                && GetItemStatus(save, SAVE_KIND_COMIC, i + 1) == ITEM_NONE) {
                ((GameSave *)save)->Flags() |= SAVE_FLAG_NEW_COMICS;
                for (int row = 0; row < SAVE_ITEMS; row += SAVE_ITEM_ROW) {
                    int item = i + 1 + row;
                    if (item >= SAVE_ITEMS)
                        break;
                    SetItemStatus(save, SAVE_KIND_COMIC, item, ITEM_OBTAINED);
                    SetItemObtainedDay(save, SAVE_KIND_COMIC, item, GetLatestDate());
                }
                break;
            }
        }
    }

    save->saveDay = today;
    gSaveManager.SetDirty(1);
    return 1;
}
