#include "wwdiy/save.h"

#define MenuEntryCounts gMenuEntryCounts  /* {32, 8, 4, 16}: MENU_* indexes */
extern const int MenuEntryCounts[4];

/* Returns 1 when every primary menu entry (JOB_TOTAL of them) is
 * complete. */
int AreAllJobsComplete(const SaveRecord *save) {
    int index;
    int count = MenuEntryCounts[JOB_TOTAL];

    for (index = 0; index < count; ++index) {
        if (save->jobStatus[index] != ENTRY_COMPLETE) return 0;
    }
    return 1;
}
