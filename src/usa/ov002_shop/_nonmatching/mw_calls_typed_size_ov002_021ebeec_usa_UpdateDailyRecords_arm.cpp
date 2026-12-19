/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateDailyRecords ov002_021ebeec_usa_UpdateDailyRecords
#define gSaveManager target_021a2d24
#define gSaveWorkBuffer target_021a5d24
#define GetItemStatus target_0202a48c
#define SetItemStatus target_0202a478
#define GetLatestDate target_0202d3c4
#define RollDailyGameSales target_021f26e0
#define IsTutorialScriptDone target_02034e88
#define GetDateTimeFields target_0200131c
#define LoadCreationHeader target_0202bddc
#define IsCreationFromThisSave target_0202878c
#define ClampInt_021eaaec target_021eaaec
#define SetSaveFlag target_021dfe10
#define SetItemObtainedDay target_0202a688
#define gSaveManagerHigh target_021cad24
#define gTutorialScript target_021cc990
#define UpdateDailyRecords_data_021ed3bc target_021ed3bc
#define UpdateDailyRecords_data_021ed3d4 target_021ed3d4
/* NAMES END */
#include "wwdiy/save.h"
typedef unsigned int u32;

extern "C" {
int GetLatestDate(void);
int IsTutorialScriptDone(u8 *script);
void GetDateTimeFields(int day, u32 *year, u32 *month, u32 *monthDay, u32 *weekday);
/* Loads creation `slot` of `kind` into `creation` (source 0 a shelf slot, 1 a
 * built-in game); 0 when there is none. */
int LoadCreationHeader(SaveManager *save, CreationHeader *creation, int kind, int source, int slot);
int IsCreationFromThisSave(SaveManager *save, CreationHeader *creation, int a);
u32 RollDailyGameSales(CreationHeader *game, u16 unused, int age);
void ClampInt_021eaaec(int *value, int min, int max);
void SetSaveFlag(SaveManager *save, int bit, int value);
int GetItemStatus(SaveManager *save, int kind, int item);
void SetItemStatus(SaveManager *save, int kind, int item, int status);
void SetItemObtainedDay(SaveManager *save, int kind, int item, int day); /* sets obtainedDay */

extern SaveManager gSaveManager;
extern CreationHeader gSaveWorkBuffer;   /* SaveManager.workBuffers[0] */
extern u8 gSaveManagerHigh[];            /* SaveManagerHigh */
extern u8 gTutorialScript[];
extern int target_021ed24c[];            /* the pool of constants the two tables below are in */
extern int UpdateDailyRecords_data_021ed3bc[];            /* 50, 100, 200, 300, 400, 500 */
extern u32 UpdateDailyRecords_data_021ed3d4[];            /* 100, 300, 500, 1000, 2000, 3000, 4000 */
}

#define gSave gSaveManager.record
#define gSalesSources (target_021ed24c + 9)      /* {0, 1}: shelf slots, built-in games */
#define gSalesCounts (target_021ed24c + 17)      /* {90, 90} */
#define gGameSalesMedals UpdateDailyRecords_data_021ed3bc         /* copies of one game for medals 30-35 */
#define gBrandSalesMedals UpdateDailyRecords_data_021ed3d4        /* copies of the brand for medals 23-29 */

/* The sales tables of the save come in pairs, the player's games first and
 * the built-in ("Builtin") ones right after: table `group` of the pair. */
#define SALES_TABLE(table, group) \
    ((u16 *)((u8 *)&gSave.table + (group) * sizeof(gSave.table)))
/* Byte `index` of a byte table, indexed by hand: the arrays themselves
 * (gSave.medalState[...]) compile to other address arithmetic. */
#define SAVE_BYTE(field, index) (*(u8 *)((u8 *)&gSaveManager + (OFFSET_OF(SaveRecord, field) + (index))))
#define SALES_OWN 0
#define SALES_GROUPS 2
#define SALES_MAX 9999
#define BRAND_SALES_MAX 999999
#define SALES_WEEKS 12
/* A game's days are rolled up to this many days after it was added. */
#define SALES_DAYS ((SALES_WEEKS + 2) * 7)
#define CLAMP_SALES(count) ((count) > SALES_MAX ? SALES_MAX : (count))

#define MEDAL_BRAND_SALES 23                     /* 23-29 "Software from your brand has sold 100+ copies." */
#define BRAND_SALES_MEDALS 7
#define MEDAL_GAME_SALES 30                      /* 30-35 "Your game ... has sold 50+ copies." */
#define CHARACTER_STAGES 5                       /* Mona, Jimmy T., Ashley, Orbulon, 9-Volt */
#define STAGE_LAST_ITEM 90                       /* + stage: the stage's boss game */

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
 *   a day per row.
 *
 * Draft: not matching yet. The retail code keeps the addresses of the table
 * pairs in two-element arrays on its stack, so it probably has
 * u16 *total[2] = { save.totalSales, save.totalSalesBuiltin } and so on
 * instead of SALES_TABLE. */
extern "C" int UpdateDailyRecords(void)
{
    int last = gSave.saveDay;
    int today = GetLatestDate();
    int group, slot, medal;
    u32 year, month, monthDay, weekday;
    int weekEnd, lastDayOfWeek;      /* both as day number % 7 */

    if (last >= today)
        return 0;

    if (IsTutorialScriptDone(gTutorialScript)) {
        year = 0;
        weekday = 0;
        month = 1;
        monthDay = 1;
        GetDateTimeFields((u16)last, &year, &month, &monthDay, &weekday);
        weekEnd = (u32)(last + 7 - weekday) % 7;
        lastDayOfWeek = last % 7;

        medal = 0;
        for (group = 0; group < SALES_GROUPS; group++) {
            int count = gSalesCounts[group];
            int source = gSalesSources[group];
            u16 *unused = SALES_TABLE(unknown0ab4, group);
            u16 *total = SALES_TABLE(totalSales, group);
            u16 *lastDay = SALES_TABLE(salesToday, group);
            u16 *yesterday = SALES_TABLE(salesYesterday, group);
            u16 *weekly = SALES_TABLE(weeklySales, group);
            u16 *lastWeek = SALES_TABLE(salesLastWeek, group);
            u16 *thisWeek = SALES_TABLE(salesThisWeek, group);

            for (slot = 0; slot < count; slot++) {
                u16 *gameWeeks;
                int isOwn, rolled, addedDay, age, week, dayOfGameWeek, dayOfWeek, day;
                int end;

                if (LoadCreationHeader(&gSaveManager, &gSaveWorkBuffer, SAVE_KIND_GAME, source, slot) == 0)
                    continue;
                gameWeeks = weekly + slot * SALES_WEEKS;
                isOwn = 0;
                if (group == SALES_OWN && IsCreationFromThisSave(&gSaveManager, &gSaveWorkBuffer, 1) != 0
                    && gSaveWorkBuffer.origin == CREATION_OWN)
                    isOwn = 1;
                rolled = 0;
                if (source == 0)
                    addedDay = gSaveWorkBuffer.addedDay;
                else
                    addedDay = *(u16 *)((u8 *)&gSave + (OFFSET_OF(SaveRecord, obtainedDay) + slot * 2)); /* obtainedDay[SAVE_KIND_GAME][slot] */
                age = last - addedDay;
                week = age / 7;
                dayOfGameWeek = age - week * 7;
                dayOfWeek = lastDayOfWeek;
                end = addedDay + SALES_DAYS;
                ClampInt_021eaaec(&end, 0, today);
                if (week < 0)
                    week = 0;
                if (dayOfGameWeek < 0)
                    dayOfGameWeek = 0;
                for (day = last; day < end; day++) {
                    if (day < addedDay)
                        continue;
                    {
                        int isWeekEnd = dayOfWeek == weekEnd;
                        u32 sold = 0;
                        u32 sum;
                        if (week < SALES_WEEKS) {
                            sold = RollDailyGameSales(&gSaveWorkBuffer, unused[slot], age);
                            if (isOwn) {
                                gSave.brandCopiesSold += sold;
                                if (gSave.brandCopiesSold > BRAND_SALES_MAX)
                                    gSave.brandCopiesSold = BRAND_SALES_MAX;
                            }
                            sum = sold + gameWeeks[week];
                            gameWeeks[week] = CLAMP_SALES(sum);
                        }
                        yesterday[slot] = lastDay[slot];
                        lastDay[slot] = sold;
                        sum = sold + thisWeek[slot];
                        thisWeek[slot] = CLAMP_SALES(sum);
                        sum = sold + total[slot];
                        total[slot] = CLAMP_SALES(sum);
                        if (isWeekEnd) {
                            lastWeek[slot] = thisWeek[slot];
                            thisWeek[slot] = 0;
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
                        rolled = 1;
                    }
                }
                /* The last of the six game sales medals is earned. */
                if (gSave.medalState[MEDAL_GAME_SALES + SAVE_MEDAL_GAME_NAMES - 1] != 0)
                    continue;
                if (rolled && isOwn) {
                    for (; medal < SAVE_MEDAL_GAME_NAMES; medal++) {
                        if (SAVE_BYTE(medalState[MEDAL_GAME_SALES], medal) == 0) {
                            int i;
                            u8 *title;
                            u8 *name;
                            if (total[slot] <= gGameSalesMedals[medal])
                                break;
                            SAVE_BYTE(medalState[MEDAL_GAME_SALES], medal) = 1;
                            gSaveWorkBuffer.title[SAVE_GAME_NAME_BYTES - 1] = 0;
                            title = gSaveWorkBuffer.title;
                            name = gSave.medalGameNames[medal];
                            for (i = 0; i < SAVE_GAME_NAME_BYTES; i++)
                                name[i] = title[i];
                        }
                    }
                }
            }
        }

        for (medal = 0; medal < BRAND_SALES_MEDALS; medal++) {
            if (SAVE_BYTE(medalState[MEDAL_BRAND_SALES], medal) == 0 && gSave.brandCopiesSold > gBrandSalesMedals[medal])
                SAVE_BYTE(medalState[MEDAL_BRAND_SALES], medal) = 1;
        }

        /* `medal` is used again as the counter: first a stage, then a comic. */
        for (medal = 0; medal < CHARACTER_STAGES - 1; medal++) {
            if (SAVE_BYTE(stageState[0], medal) != 0 && SAVE_BYTE(stageState[1], medal) == 0) {
                int stage = medal + 1;
                int item;
                int first = stage * SAVE_ITEM_ROW;
                SetSaveFlag(&gSaveManager, stage + 2, 1);   /* "We just got in Jimmy T. games!" ... */
                for (item = first; item < first + SAVE_ITEM_ROW; item++) {
                    if (GetItemStatus(&gSaveManager, SAVE_KIND_GAME, item) == ITEM_NONE)
                        SetItemStatus(&gSaveManager, SAVE_KIND_GAME, item, ITEM_ARRIVED);
                }
                if (GetItemStatus(&gSaveManager, SAVE_KIND_GAME, stage + STAGE_LAST_ITEM) == ITEM_NONE)
                    SetItemStatus(&gSaveManager, SAVE_KIND_GAME, stage + STAGE_LAST_ITEM, ITEM_ARRIVED);
                break;
            }
        }

        for (medal = 0; medal < SAVE_ITEM_ROW - 1; medal++) {
            if (GetItemStatus(&gSaveManager, SAVE_KIND_COMIC, medal) != ITEM_NONE
                && GetItemStatus(&gSaveManager, SAVE_KIND_COMIC, medal + 1) == ITEM_NONE) {
                int row;
                *(u32 *)&gSave.flags |= SAVE_FLAG_NEW_COMICS;   /* the cast changes the code */
                for (row = 0; row < SAVE_ITEMS; row += SAVE_ITEM_ROW) {
                    int item = medal + 1 + row;
                    if (item >= SAVE_ITEMS)
                        break;
                    SetItemStatus(&gSaveManager, SAVE_KIND_COMIC, item, ITEM_OBTAINED);
                    SetItemObtainedDay(&gSaveManager, SAVE_KIND_COMIC, item, GetLatestDate());
                }
                break;
            }
        }
    }

    gSave.saveDay = today;
    gSaveManagerHigh[OFFSET_OF(SaveManagerHigh, dirty)] = 1;
    return 1;
}
