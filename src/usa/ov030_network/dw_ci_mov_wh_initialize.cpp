#include "wwdiy/dwc_move.h"

/* Clears the link's variables and starts the wireless manager. (Retail loads
 * the work's address again for every store.) */
extern "C" MovInitResult DWCi_MOV_WH_Initialize()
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
    if (DWCi_MOV_WH_StateInInitialize() == 0)
        return MOV_INIT_FAILED;
    return MOV_INIT_OK;
}
