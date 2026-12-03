typedef unsigned char u8;
extern "C" {
extern u8 *target_021a2b90;
int target_021f2d08(u8 *);
void target_021f37a0(u8 *, int, int), target_021f43c0(u8 *, int);
}

extern "C" int ov005_021de4e0_usa_IsLeapYear(int year) {
  if (year % 4 == 0 && year % 100 != 0 || year % 400 == 0)
    return 1;
  return 0;
}
