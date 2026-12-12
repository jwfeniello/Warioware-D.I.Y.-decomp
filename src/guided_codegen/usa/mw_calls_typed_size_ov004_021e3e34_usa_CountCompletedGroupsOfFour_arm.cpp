/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CountCompletedGroupsOfFour ov004_021e3e34_usa_CountCompletedGroupsOfFour
#define gSaveManager target_021a2d24
#define GetMenuSlotStatePrimary target_0202a4d8
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 gSaveManager[];
int GetMenuSlotStatePrimary(u8 *, int, int);
}

extern "C" u8 CountCompletedGroupsOfFour() {
  int run = 0;
  u8 groups = 0;
  for (int i = 0; i < 16; i++) {
    if (GetMenuSlotStatePrimary(gSaveManager, 0, i) == 3) {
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
