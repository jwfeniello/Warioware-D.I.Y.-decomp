typedef unsigned char u8;
struct Date {
  int year, month, day;
};
extern "C" {
extern u8 *target_021a2b90;
void target_020b68d0(void *, int),
    target_021efdc0(u8 *, int, int *, int *, int *, const char *);
int target_021de5a8(int, int, int, int, int, int);
}

extern "C" void ov005_021efc98_usa_GetTransferTimeRemaining(u8 *s, int *days,
                                                            int *hours,
                                                            int *minutes,
                                                            const char *entry) {
  Date end, start;
  target_020b68d0(&end, 12);
  target_020b68d0(&start, 12);
  int d = 0;
  int h = 0;
  int m = 0;
  target_021efdc0(s, 1, &end.year, &end.month, &end.day, entry);
  start.year = *(int *)(target_021a2b90 + 0x754) + 2000;
  start.month = *(int *)(target_021a2b90 + 0x758);
  start.day = *(int *)(target_021a2b90 + 0x75c);
  int delta = target_021de5a8(start.year, start.month, start.day, end.year,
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
