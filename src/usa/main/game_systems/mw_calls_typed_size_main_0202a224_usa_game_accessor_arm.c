/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AreAllPrimaryEntriesComplete main_0202a224_usa_game_accessor
#define gMenuEntryCounts target_020c0df0
/* NAMES END */
#include "wwdiy/save.h"

#define MenuEntryCounts gMenuEntryCounts  /* {32, 8, 4, 16}: MENU_* indexes */
extern const int MenuEntryCounts[4];

/* Returns 1 when every primary menu entry (MENU_PRIMARY_TOTAL of them) is
 * complete. */
int AreAllPrimaryEntriesComplete(const SaveRecord *save) {
    int index;
    int count = MenuEntryCounts[MENU_PRIMARY_TOTAL];

    for (index = 0; index < count; ++index) {
        if (save->entryStatusPrimary[index] != ENTRY_COMPLETE) return 0;
    }
    return 1;
}
