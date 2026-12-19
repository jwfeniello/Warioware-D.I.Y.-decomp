/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetCreationSlotEntry main_0202a350_usa_m2c
#define ClearGameSlotTables main_02028b90_usa_m2c
#define GetJobSlotEntry target_0202a448
/* NAMES END */
#include "wwdiy/save.h"

u16 GetJobSlotEntry();

/* Where a creation is (a part of enum LoadSource in the source of
 * LoadCreation). */
#define SOURCE_SHELF 0                     /* groupSlots */
#define SOURCE_SMALL_SLOT 3                /* smallSlots */
#define SOURCE_EXTRA_SLOT 6                /* extraSlots, the job games */
#define SOURCE_PAIR_SLOT 10                /* groupPairSlots */

/* The slot entry (block number + 1 and SLOT_* flags) of creation `index` of
 * a source; 0 for sources without slots. */
u16 GetCreationSlotEntry(SaveRecord *save, int kind, int source, int index) {
    u16 entry;

    entry = 0;
    switch (source) {
    case SOURCE_PAIR_SLOT:
        entry = save->groupPairSlots[kind][index];
        break;
    case SOURCE_SHELF:
        entry = save->groupSlots[kind][index];
        break;
    case SOURCE_SMALL_SLOT:
        entry = save->smallSlots[kind][index];
        break;
    case SOURCE_EXTRA_SLOT:
        entry = GetJobSlotEntry(save, kind, index);
        break;
    }
    return entry;
}

/* Clears the sales and the best scores of a place of the games shelf, when
 * its game is replaced. Only games have them; the kind is tested at every
 * table because each is cleared by an inlined setter. */
void ClearGameSlotTables(SaveRecord *save, int kind, int slot) {
    int week;
    int place;

    if (kind == SAVE_KIND_GAME) {
        save->unknown0ab4[slot] = 0;
    }
    if (kind == SAVE_KIND_GAME) {
        save->totalSales[slot] = 0;
    }
    if (kind == SAVE_KIND_GAME) {
        save->salesToday[slot] = 0;
    }
    if (kind == SAVE_KIND_GAME) {
        save->salesYesterday[slot] = 0;
    }
    week = 0;
    do {
        if (kind == SAVE_KIND_GAME) {
            save->weeklySales[slot][week] = 0;
        }
        week += 1;
    } while (week < 12);
    if (kind == SAVE_KIND_GAME) {
        save->salesLastWeek[slot] = 0;
    }
    if (kind == SAVE_KIND_GAME) {
        save->salesThisWeek[slot] = 0;
    }
    place = 0;
    do {
        if (kind == SAVE_KIND_GAME) {
            save->bestScores[slot][place] = 0;
        }
        place += 1;
    } while (place < 3);
}
