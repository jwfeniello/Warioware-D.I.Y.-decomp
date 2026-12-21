int RTC_GetDate();                 /* reads the date, probably; 0 when it worked */
int RTC_ConvertDateToDay();

#define MAX_DAY 0xFFFF

/* Today's number, counted from the first day of 2000; 0 when the
 * clock cannot be read. Every day in the save and the creations is one. */
unsigned short GetCurrentDayNumber(void) {
    int date[4];                           /* year, month, day, weekday */
    int day;

    day = 0;
    if (RTC_GetDate(date) == 0) {
        day = RTC_ConvertDateToDay(date);
        if (day > MAX_DAY) {
            day = MAX_DAY;
        }
    }
    return day;
}
