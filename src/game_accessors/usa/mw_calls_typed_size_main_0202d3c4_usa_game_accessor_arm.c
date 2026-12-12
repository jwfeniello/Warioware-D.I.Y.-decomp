/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetLatestDate main_0202d3c4_usa_game_accessor
#define GetCurrentDayNumber target_0202d37c
/* NAMES END */
#include "wwdiy/save.h"

#define gSaveManager target_021a2d24
extern SaveManager gSaveManager;
unsigned short GetCurrentDayNumber(void);

/* Returns today's day number, or the day of the last save when that is
 * later (probably so that a clock set back does not date things earlier). */
unsigned int GetLatestDate(void) {
    unsigned int day = gSaveManager.record.saveDay;
    unsigned int today = GetCurrentDayNumber();
    if (day <= today) day = today;
    return day;
}
