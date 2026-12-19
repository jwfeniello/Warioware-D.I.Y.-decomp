/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetCurrentDayNumber main_0202d37c_usa_m2c_sweep_sp2p4_frame_10
#define WaitRtcCommand_c518 target_0209c588
#define RTC_ConvertDateToDay target_0209cd70
/* NAMES END */
int WaitRtcCommand_c518();                 /* reads the date, probably; 0 when it worked */
int RTC_ConvertDateToDay();

#define MAX_DAY 0xFFFF

/* Today's number, counted from the first day of 2000; 0 when the
 * clock cannot be read. Every day in the save and the creations is one. */
unsigned short GetCurrentDayNumber(void) {
    int date[4];                           /* year, month, day, weekday */
    int day;

    day = 0;
    if (WaitRtcCommand_c518(date) == 0) {
        day = RTC_ConvertDateToDay(date);
        if (day > MAX_DAY) {
            day = MAX_DAY;
        }
    }
    return day;
}
