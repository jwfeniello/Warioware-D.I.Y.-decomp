/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define _DWCi_MOVStartWaitChild ov030_0224157c_usa_m2c
#define DWCi_MOVStartAdmitChild ov030_02241080_usa_m2c
#define archive_cbReadRom ov030_02241f6c_usa_m2c
#define DWCi_GetChildInfo ov030_022414c4_usa_m2c
#define gMoveId target_022557cc
#define DWCi_MOV_MBP_Init target_0223f03c
#define _DWCi_MOVPrepare target_02241000
#define DWCi_MOV_WH_Initialize target_02240930
#define FS_NotifyArchiveAsyncEnd target_020989ec
#define MB_CommGetChildUser target_020a0b2c
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Starts the Download Play parent under the session's ID. */
void _DWCi_MOVStartWaitChild(void)
{
    DWCi_MOV_MBP_Init(gMoveId->game.ggid, gMoveId->tgid);
}

/* Starts looking for the other DS, when nothing is running. */
int DWCi_MOVStartAdmitChild(void)
{
    u8 state;

    state = gMoveId->state;
    if (state != MOVE_ID_READY && state != MOVE_ID_ENDED_CANCEL && state != MOVE_ID_ENDED_ERROR) {
        return 0;
    }
    _DWCi_MOVPrepare();
    DWCi_MOV_WH_Initialize();
    gMoveId->state = MOVE_ID_START_WIRELESS;
    return 1;
}

/* The card has been read for the archive. */
void archive_cbReadRom(FileArchive *archive)
{
    FS_NotifyArchiveAsyncEnd(archive, 0);
}

/* The owner's name and color of the other DS. */
void *DWCi_GetChildInfo(void)
{
    return MB_CommGetChildUser(1);
}
