typedef unsigned char u8;
#include "wwdiy/company.h"
extern "C" {
extern u8 gSaveManager[];
int GetTechniqueStatus(u8 *, int, int);
}

#define TECHNIQUES_PER_GROUP 8

/* Counts the groups of eight techniques completed in a row from the
 * first, as CountCompletedGroupsOfFour does for the jobs. */
extern "C" u8 CountCompletedTechniqueGroups() {
  int run = 0;
  u8 groups = 0;
  for (int i = 0; i < COMPANY_TECHNIQUES; i++) {
    if (GetTechniqueStatus(gSaveManager, 0, i) == COMPANY_STATUS_COMPLETE) {
      ++run;
      if (run >= TECHNIQUES_PER_GROUP) {
        ++groups;
        run = 0;
      }
    } else
      return groups;
  }
  return groups;
}
