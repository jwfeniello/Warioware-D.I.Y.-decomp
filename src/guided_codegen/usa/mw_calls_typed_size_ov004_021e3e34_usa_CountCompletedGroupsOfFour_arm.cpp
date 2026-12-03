typedef unsigned char u8;
extern "C" {
extern u8 target_021a2d24[];
int target_0202a4d8(u8 *, int, int);
}

extern "C" u8 ov004_021e3e34_usa_CountCompletedGroupsOfFour() {
  int run = 0;
  u8 groups = 0;
  for (int i = 0; i < 16; i++) {
    if (target_0202a4d8(target_021a2d24, 0, i) == 3) {
      ++run;
      if (run >= 4) {
        ++groups;
        run = 0;
      }
    } else
      return groups;
  }
  return groups;
}
