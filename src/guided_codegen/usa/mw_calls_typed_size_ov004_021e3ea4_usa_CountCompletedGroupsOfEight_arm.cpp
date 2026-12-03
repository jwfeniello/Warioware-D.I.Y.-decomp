typedef unsigned char u8;
extern "C" {
extern u8 target_021a2d24[];
int target_0202a4fc(u8 *, int, int);
}

extern "C" u8 ov004_021e3ea4_usa_CountCompletedGroupsOfEight() {
  int run = 0;
  u8 groups = 0;
  for (int i = 0; i < 32; i++) {
    if (target_0202a4fc(target_021a2d24, 0, i) == 3) {
      ++run;
      if (run >= 8) {
        ++groups;
        run = 0;
      }
    } else
      return groups;
  }
  return groups;
}
