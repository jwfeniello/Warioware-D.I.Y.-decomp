/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsDateNotPassed ov005_022015f0_usa_context
#define CompareDates target_021de788
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern int CompareDates();             /* year, month, day, year, month, day: 1 if the first is earlier, 0, -1 */
extern unsigned char *gCenterWork;

/* Whether the last day given is today or still to come, by the server's clock.
 * The year 2000 ("00" in a file's name) means there is no end. */
int IsDateNotPassed(int scene, int year, int month, int day) {
    if (year == CENTER_YEAR_BASE) {
        return 1;
    }
    if (year <= CENTER_YEAR_BASE) {
        return 0;
    }
    if (month <= 0) {
        return 0;
    }
    if (day <= 0) {
        return 0;
    }
    if (CompareDates(CENTER_WIFI->date.year + CENTER_YEAR_BASE, CENTER_WIFI->date.month, CENTER_WIFI->date.day, year, month, day) >= 0) {
        return 1;
    }
    return 0;
}
