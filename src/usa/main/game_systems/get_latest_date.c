#include "wwdiy/save.h"

#define gSaveManager target_021a2d24
#include "wwdiy/decls/main_game_systems.h"
extern SaveManager gSaveManager;

/* Returns today's day number, or the day of the last save when that is
 * later (probably so that a clock set back does not date things earlier). */
unsigned int GetLatestDate(void) {
    unsigned int day = gSaveManager.record.saveDay;
    unsigned int today = GetCurrentDayNumber();
    if (day <= today) day = today;
    return day;
}
