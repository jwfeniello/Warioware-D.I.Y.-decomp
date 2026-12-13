/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetSaveTableEntryC1EOrCD4 ov002_021ebe58_usa_context
#define GetSaveTableEntry2154Or220A ov002_021ebe18_usa_context
#define GetSaveTableEntryEF2OrFA8 ov002_021ebdd8_usa_context
#define GetSaveTableEntryD88OrE3E ov002_021ebd98_usa_context
#define IsMenuRecordValid ov002_021eb548_usa_context
#define GetSaveTableEntryC1E target_0202a510
#define GetSaveTableEntryCD4 target_0202a528
#define GetSaveTableEntryD88 target_0202a540
#define GetSaveTableEntryE3E target_0202a558
#define GetSaveTableEntryEF2 target_0202a570
#define GetSaveTableEntryFA8 target_0202a588
#define GetSaveTableEntry2154 target_0202a5e0
#define GetSaveTableEntry220A target_0202a5f8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/shop.h"

extern s32 GetSaveTableEntryC1E();
extern s32 GetSaveTableEntryCD4();
extern s32 GetSaveTableEntryD88();
extern s32 GetSaveTableEntryE3E();
extern s32 GetSaveTableEntryEF2();
extern s32 GetSaveTableEntryFA8();
extern s32 GetSaveTableEntry2154();
extern s32 GetSaveTableEntry220A();

/* Reads one of a pair of per-slot u16 stat tables of the save
 * (SaveRecord.stat*: the primary table for `table` 0, the secondary one for
 * 1, as named); 0 for other tables. SortMenuEntriesByScore passes these to
 * CollectScoredMenuEntries. */
s32 GetSaveTableEntryC1EOrCD4(s32 *save, s32 table, s32 slot, s32 extra) {
    switch (table) {
    case 0:
        return (s32) GetSaveTableEntryC1E((s32) save, slot, extra);
    case 1:
        return (s32) GetSaveTableEntryCD4((s32) save, slot, extra);
    default:
        return 0;
    }
}

/* The same for another pair of tables. */
s32 GetSaveTableEntry2154Or220A(s32 *save, s32 table, s32 slot, s32 extra) {
    switch (table) {
    case 0:
        return (s32) GetSaveTableEntry2154((s32) save, slot, extra);
    case 1:
        return (s32) GetSaveTableEntry220A((s32) save, slot, extra);
    default:
        return 0;
    }
}

/* The same for another pair of tables. */
s32 GetSaveTableEntryEF2OrFA8(s32 *save, s32 table, s32 slot, s32 extra) {
    switch (table) {
    case 0:
        return (s32) GetSaveTableEntryEF2((s32) save, slot, extra);
    case 1:
        return (s32) GetSaveTableEntryFA8((s32) save, slot, extra);
    default:
        return 0;
    }
}

/* The same for another pair of tables. */
s32 GetSaveTableEntryD88OrE3E(s32 *save, s32 table, s32 slot, s32 extra) {
    switch (table) {
    case 0:
        return (s32) GetSaveTableEntryD88((s32) save, slot, extra);
    case 1:
        return (s32) GetSaveTableEntryE3E((s32) save, slot, extra);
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

