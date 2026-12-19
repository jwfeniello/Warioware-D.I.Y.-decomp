/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RankShopSales ov002_021eb5e4_usa_m2c_abi_sweep_sp2p4_natural_s
#define MI_CpuFill8 target_0209561c
#define CompareScoreRecords target_021ebe98
#define FreeHeapLocked target_0200274c
#define qsort target_020ab0b0
#define IsRankableItem target_021ebd1c
#define AllocWithFlags target_02002730
#define CollectScoredMenuEntries target_021ebc28
#define SplitRankingByGroup target_021eb87c
#define gSaveManager target_021a2d24
#define GetGameSalesToday target_021ebd98
#define GetGameSalesLastWeek target_021ebe18
#define GetGameTotalSales target_021ebe58
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef signed char s8;
#include "wwdiy/shop.h"
#define NULL 0

/* Declared without prototypes, as the matched code was compiled. */
s32 FreeHeapLocked();
s32 MI_CpuFill8();
s32 qsort();
extern s32 gSaveManager;
s16 IsRankableItem();
s32 GetGameSalesToday();
s32 GetGameSalesLastWeek();
s32 GetGameTotalSales();
s32 CompareScoreRecords();
u32 AllocWithFlags();
u32 CollectScoredMenuEntries();
void SplitRankingByGroup();

/* Ranks the saved items (of `save`, gSaveManager when null) by three
 * per-slot stats: collects the scored entries of each stat into a heap
 * buffer (0x21C0 bytes = 180 ShopRankEntry), sorts them with
 * CompareScoreRecords and fills the rank tables and the item rank bytes.
 * Does nothing when `filter` is set. The scene comes in as an int, and the
 * addresses stay integer arithmetic with literal offsets, as the matched
 * code was compiled; &scene->itemRanks[0] or SHOP_OFFSET compile
 * differently. The offsets: 0x2E8B4 + i * 0x5A itemRanks[i]; 0x2DD74,
 * 0x2DF54, 0x2E134 ownRanks[0..2]; 0x2E314, 0x2E4F4, 0x2E6D4 builtinRanks[0..2]. */
void RankShopSales(s32 scene, s32 (*filter)(s32, s32 unused2, u32 unused3, s32), s32 *save) {
    s32 *source;
    s32 entry;
    s32 kind;
    s32 rank;
    u32 count1;
    u32 entries1;
    u32 entries2;
    u32 entries3;
    u32 count3;
    u32 count2;

    source = save;
    if (filter == NULL) {
        if (source == NULL) {
            source = &gSaveManager;
        }
        entries1 = AllocWithFlags(0x21C0, 0);
        entries2 = AllocWithFlags(0x21C0, 0);
        entries3 = AllocWithFlags(0x21C0, 0);
        MI_CpuFill8(scene + 0x2E8B4, 0, 0x5A);
        MI_CpuFill8(scene + 0x2E90E, 0, 0x5A);
        MI_CpuFill8(scene + 0x2E968, 0, 0x5A);
        MI_CpuFill8(scene + 0x2E9C2, 0, 0x5A);
        for (kind = 0; kind < SHOP_KINDS; kind++) {
            for (rank = 0; rank < SHOP_RANKS; rank++) {
            /* ownRanks[kind][rank].index and builtinRanks[kind][rank].index = -1 */
            entry = (rank * 0x30) + ((kind * 0x1E0) + scene);
            *(s8 *)(entry + 0x2DD75) = -1;
            *(s8 *)(entry + 0x2E315) = -1;
            }
        }
        count1 = CollectScoredMenuEntries(scene, source, entries1, filter, IsRankableItem, GetGameSalesToday);
        count2 = CollectScoredMenuEntries(scene, source, entries2, filter, IsRankableItem, GetGameSalesLastWeek);
        count3 = CollectScoredMenuEntries(scene, source, entries3, filter, IsRankableItem, GetGameTotalSales);
        qsort(entries1, count1, 0x30 /* sizeof(ShopRankEntry) */, CompareScoreRecords);
        qsort(entries2, count2, 0x30, CompareScoreRecords);
        qsort(entries3, count3, 0x30, CompareScoreRecords);
        SplitRankingByGroup(scene, entries1, count1, scene + 0x2DD74, scene + 0x2E314,
                               scene + 0x2E8B4, scene + 0x2E968);
        SplitRankingByGroup(scene, entries2, count2, scene + 0x2DF54, scene + 0x2E4F4, 0, 0);
        SplitRankingByGroup(scene, entries3, count3, scene + 0x2E134, scene + 0x2E6D4,
                               scene + 0x2E90E, scene + 0x2E9C2);
        if (entries1 != 0) {
            FreeHeapLocked(entries1);
        }
        if (entries2 != 0) {
            FreeHeapLocked(entries2);
        }
        if (entries3 != 0) {
            FreeHeapLocked(entries3);
        }
    }
}
