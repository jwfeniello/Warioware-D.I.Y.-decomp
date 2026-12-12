/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AreAllSecondaryEntriesComplete main_0202a260_usa_game_accessor
#define gMenuEntryCounts target_020c0df0
/* NAMES END */
#include "wwdiy/save.h"

#define MenuEntryCounts gMenuEntryCounts  /* {32, 8, 4, 16}: MENU_* indexes */
extern const int MenuEntryCounts[4];

/* Returns 1 when every secondary menu entry (MENU_SECONDARY_TOTAL of them)
 * is complete. */
int AreAllSecondaryEntriesComplete(const SaveRecord *save) {
    int index;
    int count = MenuEntryCounts[MENU_SECONDARY_TOTAL];

    for (index = 0; index < count; ++index) {
        if (save->entryStatusSecondary[index] != ENTRY_COMPLETE) return 0;
    }
    return 1;
}
