typedef unsigned char u8;
#include "wwdiy/company.h"
extern "C" {
extern u8 gSaveManager[];
int GetJobStatus(u8 *, int, int);
}

#define JOBS_PER_GROUP 4

/* Counts the groups of four jobs completed in a row from the first: stops
 * at the first job whose status is not COMPANY_STATUS_COMPLETE. */
extern "C" u8 CountCompletedJobGroups() {
  int run = 0;
  u8 groups = 0;
  for (int i = 0; i < COMPANY_JOBS; i++) {
    if (GetJobStatus(gSaveManager, 0, i) == COMPANY_STATUS_COMPLETE) {
      ++run;
      if (run >= JOBS_PER_GROUP) {
        ++groups;
        run = 0;
      }
    } else
      return groups;
  }
  return groups;
}
