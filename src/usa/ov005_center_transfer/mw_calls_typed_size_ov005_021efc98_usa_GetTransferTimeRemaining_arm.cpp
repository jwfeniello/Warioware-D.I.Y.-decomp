/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetTransferTimeRemaining ov005_021efc98_usa_GetTransferTimeRemaining
#define MemClear target_020b68d0
#define ReadTransferDateField target_021efdc0
#define DaysBetweenTransferDates target_021de5a8
/* NAMES END */
typedef unsigned char u8;
struct Date {
  int year, month, day;
};
extern "C" {
extern u8 *target_021a2b90;
void MemClear(void *, int),
    ReadTransferDateField(u8 *, int, int *, int *, int *, const char *);
int DaysBetweenTransferDates(int, int, int, int, int, int);
}

extern "C" void GetTransferTimeRemaining(u8 *s, int *days,
                                                            int *hours,
                                                            int *minutes,
                                                            const char *entry) {
  Date end, start;
  MemClear(&end, 12);
  MemClear(&start, 12);
  int d = 0;
  int h = 0;
  int m = 0;
  ReadTransferDateField(s, 1, &end.year, &end.month, &end.day, entry);
  start.year = *(int *)(target_021a2b90 + 0x754) + 2000;
  start.month = *(int *)(target_021a2b90 + 0x758);
  start.day = *(int *)(target_021a2b90 + 0x75c);
  int delta = DaysBetweenTransferDates(start.year, start.month, start.day, end.year,
                              end.month, end.day);
  int hr = 23 - *(int *)(target_021a2b90 + 0x764);
  int mn = 60 - *(int *)(target_021a2b90 + 0x768);
  if (mn >= 60) {
    hr++;
    mn = 0;
  }
  if (hr >= 24) {
    hr = 0;
    mn = 0;
    delta++;
  }
  if (!delta && !hr && !mn)
    delta = -1;
  if (delta >= 0) {
    d = delta;
    h = hr;
    m = mn;
  }
  if (d >= 100)
    d = 99;
  if (days)
    *days = d;
  if (hours)
    *hours = h;
  if (minutes)
    *minutes = m;
}
