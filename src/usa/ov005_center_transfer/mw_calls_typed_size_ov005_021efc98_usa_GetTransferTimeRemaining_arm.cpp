/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetChallengeTimeLeft ov005_021efc98_usa_GetTransferTimeRemaining
#define ReadChallengeDate target_021efdc0
#define MemClear target_020b68d0
#define CountDaysBetween target_021de5a8
/* NAMES END */
#include "wwdiy/center.h"
struct Date {
    int year, month, day;
};
enum { CONTEST_ENTRY_END = 1 };    /* a field of ReadChallengeDate */
extern "C" {
extern CenterWork *gCenterWork;
void MemClear(void *, int),
    ReadChallengeDate(CenterScene *, int field, int *year, int *month, int *day,
                          const char *contestText);
int CountDaysBetween(int, int, int, int, int, int);
}

/* Days, hours and minutes until the design challenge closes (midnight after
 * the end date in its text); all 0 once it is over. Days stop at 99. */
extern "C" void GetChallengeTimeLeft(CenterScene *scene, int *days, int *hours,
                                         int *minutes, const char *contestText) {
    Date end, today;
    MemClear(&end, sizeof(end));
    MemClear(&today, sizeof(today));
    int daysLeft = 0;
    int hoursLeft = 0;
    int minutesLeft = 0;
    ReadChallengeDate(scene, CONTEST_ENTRY_END, &end.year, &end.month, &end.day, contestText);
    today.year = gCenterWork->year + CENTER_YEAR_BASE;
    today.month = gCenterWork->month;
    today.day = gCenterWork->day;
    int dayDelta = CountDaysBetween(today.year, today.month, today.day, end.year,
                                            end.month, end.day);
    int hour = 23 - gCenterWork->hour;
    int minute = 60 - gCenterWork->minute;
    if (minute >= 60) {
        hour++;
        minute = 0;
    }
    if (hour >= 24) {
        hour = 0;
        minute = 0;
        dayDelta++;
    }
    if (!dayDelta && !hour && !minute)
        dayDelta = -1;
    if (dayDelta >= 0) {
        daysLeft = dayDelta;
        hoursLeft = hour;
        minutesLeft = minute;
    }
    if (daysLeft >= 100)
        daysLeft = 99;
    if (days)
        *days = daysLeft;
    if (hours)
        *hours = hoursLeft;
    if (minutes)
        *minutes = minutesLeft;
}
