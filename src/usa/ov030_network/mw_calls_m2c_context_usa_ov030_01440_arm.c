/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define archive_userProc ov030_02241ec8_usa_context
#define gDwcUtilArchive target_022557d0
#define CARD_LockRom target_0209d464
#define CARD_UnlockRom target_0209d480
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* What the file system asks of the archive's owner: 9 and 10 lock and unlock
 * the card bus, 1 is not allowed (writing, probably), the rest is left to the
 * file system. */
int archive_userProc(FileHandle *file, int command)
{
    switch (command) {
    case 9:
        CARD_LockRom(gDwcUtilArchive->lockId);
        return 0;
    case 10:
        CARD_UnlockRom(gDwcUtilArchive->lockId);
        return 0;
    case 1:
        return 4;
    default:
        return 8;
    }
}
