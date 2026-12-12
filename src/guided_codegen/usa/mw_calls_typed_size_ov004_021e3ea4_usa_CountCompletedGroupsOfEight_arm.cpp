/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CountCompletedGroupsOfEight ov004_021e3ea4_usa_CountCompletedGroupsOfEight
#define gSaveManager target_021a2d24
#define GetMenuSlotStateSecondary target_0202a4fc
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 gSaveManager[];
int GetMenuSlotStateSecondary(u8 *, int, int);
}

extern "C" u8 CountCompletedGroupsOfEight() {
  int run = 0;
  u8 groups = 0;
  for (int i = 0; i < 32; i++) {
    if (GetMenuSlotStateSecondary(gSaveManager, 0, i) == 3) {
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
