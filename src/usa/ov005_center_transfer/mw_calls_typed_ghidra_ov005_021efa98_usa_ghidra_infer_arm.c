/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsWithinLastWeek ov005_021efa98_usa_ghidra_infer
#define CountDaysBetween target_021de5a8
/* NAMES END */
#include "wwdiy/center.h"
extern CenterWork *gCenterWork;
extern int CountDaysBetween();

/* Is a date less than seven days before today? The store marks such games
 * and shelves as new. */
int IsWithinLastWeek(CenterScene *scene, int year, int month, int day)
{
    int days = CountDaysBetween(year, month, day,
                                        gCenterWork->year + CENTER_YEAR_BASE,
                                        gCenterWork->month, gCenterWork->day);
    return days < 7;
}
