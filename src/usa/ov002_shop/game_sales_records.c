typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/shop.h"

extern s32 GetSlotTotalSales();
extern s32 GetBuiltinTotalSales();
extern s32 GetSlotSalesToday();
extern s32 GetBuiltinSalesToday();
extern s32 GetSlotSalesYesterday();
extern s32 GetBuiltinSalesYesterday();
extern s32 GetSlotSalesLastWeek();
extern s32 GetBuiltinSalesLastWeek();

/* Reads one of a pair of per-slot u16 stat tables of the save
 * (SaveRecord.stat*: the primary table for `table` 0, the secondary one for
 * 1, as named); 0 for other tables. RankShopSales passes these to
 * CollectScoredMenuEntries. */
s32 GetGameTotalSales(s32 *save, s32 table, s32 slot, s32 extra) {
    switch (table) {
    case 0:
        return (s32) GetSlotTotalSales((s32) save, slot, extra);
    case 1:
        return (s32) GetBuiltinTotalSales((s32) save, slot, extra);
    default:
        return 0;
    }
}

/* The same for another pair of tables. */
s32 GetGameSalesLastWeek(s32 *save, s32 table, s32 slot, s32 extra) {
    switch (table) {
    case 0:
        return (s32) GetSlotSalesLastWeek((s32) save, slot, extra);
    case 1:
        return (s32) GetBuiltinSalesLastWeek((s32) save, slot, extra);
    default:
        return 0;
    }
}

/* The same for another pair of tables. */
s32 GetGameSalesYesterday(s32 *save, s32 table, s32 slot, s32 extra) {
    switch (table) {
    case 0:
        return (s32) GetSlotSalesYesterday((s32) save, slot, extra);
    case 1:
        return (s32) GetBuiltinSalesYesterday((s32) save, slot, extra);
    default:
        return 0;
    }
}

/* The same for another pair of tables. */
s32 GetGameSalesToday(s32 *save, s32 table, s32 slot, s32 extra) {
    switch (table) {
    case 0:
        return (s32) GetSlotSalesToday((s32) save, slot, extra);
    case 1:
        return (s32) GetBuiltinSalesToday((s32) save, slot, extra);
    default:
        return 0;
    }
}

/* Whether a ranked entry is set: not null, with an index and a nonzero
 * value. The entry comes in as an int, as the matched code was compiled. */
s32 IsMenuRecordValid(void *scene, s32 entry) {
    if (entry == 0) {
        return 0;
    }
    if (((ShopRankEntry *) entry)->index == -1) {
        return 0;
    }
    if (((ShopRankEntry *) entry)->value != 0) {
        return 1;
    }
    return 0;
}

