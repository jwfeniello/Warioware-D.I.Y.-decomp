/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IncrementLifetimeCounterAndResetWork main_0202b318_usa_recovered_types
#define ResetSceneRecordSlots target_020308a0
#define ClearTrackEntryFlags target_02032028
#define DoNothing_020321e4 target_020321e4
/* NAMES END */
#include "wwdiy/save.h"

/* The code reaches the save manager (data_021a2d24) through two addresses
 * inside it, which the build links as symbols of their own. */
#define gSaveLifetimeCounters target_021a33e0  /* gSaveManager.record.lifetimeCounters (0x6bc) */
#define gSaveManagerHigh target_021cad24  /* gSaveManager + 0x28000 */
#define SAVE_MANAGER_HIGH 0x28000
extern unsigned gSaveLifetimeCounters[SAVE_KINDS];
extern u8 gSaveManagerHigh[];
#define gWriteRecord (*(u8 **)(gSaveManagerHigh + OFFSET_OF(SaveManager, writeRecord) - SAVE_MANAGER_HIGH))

extern void ResetSceneRecordSlots(u8 *game);
extern void ClearTrackEntryFlags(u8 *record);
extern void DoNothing_020321e4(u8 *comic);

/* Adds 1 to SaveRecord.lifetimeCounters[kind] and resets the creation being
 * written (SaveManager.writeRecord) for that kind: ResetSceneRecordSlots for
 * a game, ClearTrackEntryFlags for a record, nothing for a comic. Called by
 * ov016; `manager` is not used. */
void IncrementLifetimeCounterAndResetWork(SaveManager *manager, int kind) {
    gSaveLifetimeCounters[kind]++;
    switch (kind) {
    case SAVE_KIND_GAME:
        ResetSceneRecordSlots(gWriteRecord);
        return;
    case SAVE_KIND_RECORD:
        ClearTrackEntryFlags(gWriteRecord);
        return;
    case SAVE_KIND_COMIC:
        DoNothing_020321e4(gWriteRecord);
        return;
    }
}
