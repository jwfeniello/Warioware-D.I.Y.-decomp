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
