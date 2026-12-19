/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_MOV_WH_Initialize ov030_02240930_usa_DWCi_MOV_WH_Initialize
#define gMovWh target_022557c4
#define DWCi_MOV_WH_StateInInitialize target_022409c8
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Clears the link's variables and starts the wireless manager. (Retail loads
 * the work's address again for every store.) */
extern "C" int DWCi_MOV_WH_Initialize()
{
#define WORK (*(MovWhWork *volatile *)&gMovWh.work)
    WORK->recvBufferSize = 0;
    WORK->sendBufferSize = 0;
    WORK->unknown48 = 0;
    WORK->aid = 0;
    WORK->bitmap = 1;
    WORK->lastError = 0;
    WORK->userGameInfo = 0;
    WORK->userGameInfoLength = 0;
    WORK->judgeAccept = 0;
    int ok = DWCi_MOV_WH_StateInInitialize();
    if (ok)
        ok = 1;
    return ok;
}
