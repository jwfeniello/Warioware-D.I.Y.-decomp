/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CountShippedJobOrLesson main_0202b380_usa_recovered_types
#define ResetWorkGame target_020308a0
#define ResetWorkRecord target_02032028
#define ResetWorkComic target_020321e4
#define CountShippedJobOrLesson_bss_021a33ec target_021a33ec
/* NAMES END */
#include "wwdiy/save.h"

/* The code reaches the save manager (data_021a2d24) through two addresses
 * inside it, which the build links as symbols of their own. */
#define gSaveCounters06c8 CountShippedJobOrLesson_bss_021a33ec  /* gSaveManager.record.jobsShipped (0x6c8) */
#define gSaveManagerHigh target_021cad24  /* gSaveManager + 0x28000 */
#define SAVE_MANAGER_HIGH 0x28000
extern unsigned gSaveCounters06c8[SAVE_KINDS];
extern u8 gSaveManagerHigh[];
#define gWriteRecord (*(u8 **)(gSaveManagerHigh + OFFSET_OF(SaveManager, writeRecord) - SAVE_MANAGER_HIGH))

extern void ResetWorkGame(u8 *game);
extern void ResetWorkRecord(u8 *record);
extern void ResetWorkComic(u8 *comic);

/* Adds 1 to SaveRecord.jobsShipped[kind] and resets the creation being
 * written (SaveManager.writeRecord) for that kind: ResetWorkGame for
 * a game, ResetWorkRecord for a record, nothing for a comic. Called by
 * ov016; `manager` is not used. */
void CountShippedJobOrLesson(SaveManager *manager, int kind) {
    gSaveCounters06c8[kind]++;
    switch (kind) {
    case SAVE_KIND_GAME:
        ResetWorkGame(gWriteRecord);
        return;
    case SAVE_KIND_RECORD:
        ResetWorkRecord(gWriteRecord);
        return;
    case SAVE_KIND_COMIC:
        ResetWorkComic(gWriteRecord);
        return;
    }
}
