/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetGameTotalSales ov002_021ebe58_usa_context
#define GetGameSalesLastWeek ov002_021ebe18_usa_context
#define GetGameSalesYesterday ov002_021ebdd8_usa_context
#define GetGameSalesToday ov002_021ebd98_usa_context
#define IsMenuRecordValid ov002_021eb548_usa_context
#define GetSlotTotalSales target_0202a510
#define GetBuiltinTotalSales target_0202a528
#define GetSlotSalesToday target_0202a540
#define GetBuiltinSalesToday target_0202a558
#define GetSlotSalesYesterday target_0202a570
#define GetBuiltinSalesYesterday target_0202a588
#define GetSlotSalesLastWeek target_0202a5e0
#define GetBuiltinSalesLastWeek target_0202a5f8
/* NAMES END */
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
 * 1, as named); 0 for other tables. SortMenuEntriesByScore passes these to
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

