#include "wwdiy/comic_home.h"
#include "wwdiy/save.h"
#include "wwdiy/decls/main_data.h"
typedef int s32;

extern SaveManagerHigh gSaveManagerHigh;

/* Whether `panel` of the shown comic can't be edited: never while
 * nothing is locked, always while read-only, otherwise when the panel's
 * panelLocked byte is set. */
s32 IsComicPanelLocked(ComicHome *home, s32 panel) {
    if (gEditLock == COMIC_EDIT_FREE) {
        return 0;
    }
    if (gEditLock == COMIC_EDIT_READ_ONLY) {
        return 1;
    }
    if (((ComicData *)gSaveManagerHigh.writeRecord)->panelLocked[panel] != 0) {
        return 1;
    }
    return 0;
}
