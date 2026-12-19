/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateServerClock ov005_02201128_usa_UpdateTransferLocalClock
#define GetDaysInMonth target_021de52c
#define GetTransferContext_020263b8 target_020263b8
#define Transfer_GetByte31A9 target_0202648c
/* NAMES END */
#include "wwdiy/center_exchange.h"
typedef unsigned U;
/* CenterWork.date and time, with the types this code has. */
struct Date {
  U year, month, day, weekday;
};
struct Time {
  U hour, minute, second;
};
struct Clock {
  char pad[0x754];
  Date date;
  Time time;
};
#define gClock gCenterWork
#define STORE_TIME_ZONE (-8)           /* Pacific Standard Time */
extern "C" {
extern Clock *gClock;
int GetTransferContext_020263b8(), Transfer_GetByte31A9(int worker), /* online */
    target_02216590(Date *, Time *),   /* ov030, probably DWC_GetDateTime: the server's clock, UTC */
    GetDaysInMonth(int year, int month);
}

/* Every frame while online: takes the date and time from the server and turns
 * them from UTC into the store's time zone, over days, months and years. The
 * dates of the NinSoft Store go by this clock, not by the system's. */
extern "C" void UpdateServerClock() {
  if (Transfer_GetByte31A9(GetTransferContext_020263b8())) {
    Date date;
    Time time;
    if (target_02216590(&date, &time)) {
      {
        Date *out = &gClock->date;
        out->year = date.year;
        out->month = date.month;
        out->day = date.day;
        out->weekday = date.weekday;
      }
      {
        Time *out = &gClock->time;
        out->hour = time.hour;
        out->minute = time.minute;
        out->second = time.second;
      }
      int hour = gClock->time.hour + STORE_TIME_ZONE;
      while (gClock->time.minute >= 60) {
        gClock->time.minute -= 60;
        ++hour;
      }
      while (hour >= 24) {
        hour -= 24;
        gClock->date.day++;
        if (gClock->date.day >
            (U)GetDaysInMonth(gClock->date.year + CENTER_YEAR_BASE,
                               gClock->date.month)) {
          gClock->date.day = 1;
          ++gClock->date.month;
          if (gClock->date.month > 12) {
            gClock->date.month = 1;
            ++gClock->date.year;
          }
        }
      }
      while (hour < 0) {
        hour += 24;
        --gClock->date.day;
        if (gClock->date.day < 1) {
          --gClock->date.month;
          if (gClock->date.month < 1) {
            gClock->date.month = 12;
            if (gClock->date.year)
              gClock->date.year--;
          }
          gClock->date.day = GetDaysInMonth(
              gClock->date.year + CENTER_YEAR_BASE, gClock->date.month);
        }
      }
      gClock->time.hour = hour;
    }
  }
}
