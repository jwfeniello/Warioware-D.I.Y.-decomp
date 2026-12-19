/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSaveDayAndMacCheck main_0202b1b0_usa_m2c_sweep_sp2p4_natural_s
#define GetCurrentDayNumber target_0202d37c
#define SaveMatchesMacAddress target_02028870
/* NAMES END */
#include "wwdiy/save.h"

int SaveMatchesMacAddress();
unsigned int GetCurrentDayNumber();

/* Resets what the save manager remembers outside the record: nothing to
 * write, no creation selected, and whether the clock of the DS went back
 * (dayWentBack) or the save was used in another DS since the last time
 * (savedLaterElsewhere). */
void UpdateSaveDayAndMacCheck(SaveManager *manager) {
    int kind;
    signed char wentBack;
    signed char elsewhere;
    u16 savedDay;
    u16 lastDay;
    u8 *base;

    manager->dirty = 0;
    savedDay = manager->record.saveDay;
    if (GetCurrentDayNumber() < savedDay) {
        wentBack = 1;
    } else {
        wentBack = 0;
    }
    manager->dayWentBack = wentBack;
    elsewhere = 0;
    if (SaveMatchesMacAddress(manager) == 0) {
        lastDay = manager->record.saveDay;
        if (GetCurrentDayNumber() > lastDay) {
            elsewhere = 1;
        }
    }
    kind = 0;
    manager->savedLaterElsewhere = elsewhere;
    manager->writeRecord = 0;
    do {
        base = (u8 *)manager + kind * 4;   /* the retail code adds the index first */
        ((SaveManager *)base)->pairSlot[0] = 0;
        ((SaveManager *)base)->unknown28b3c[0] = 0;
        kind += 1;
        ((SaveManager *)base)->selection[0] = 0;
    } while (kind < SAVE_KINDS);
    manager->unknown28b54 = 0;
}
