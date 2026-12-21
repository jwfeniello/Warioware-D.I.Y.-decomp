#include "wwdiy/dwc_move.h"

/* Before a session: a new session ID and the first of the data to send. */
void _DWCi_MOVPrepare(void)
{
    DWCi_MOV_WH_SetGgid(gMoveId->game.ggid);
    gMoveId->state = MOVE_ID_READY;
    gMoveId->tgid = WM_GetNextTgid();
    MI_CpuCopy8(gMoveId->sendData, gMoveId->dataHead, sizeof(gMoveId->dataHead));
    gMoveId->host = 0;
    gMoveId->messageCount = 0;
    gMoveId->tgid++;
}

/* Only the DS that downloaded the program from us may connect for the user
 * ID; notes who it is. */
int dwc_moveid_JudgeConnectableChild(void *child)
{
    int player;

    player = DWCi_MOV_MBP_GetPlayerNo((u8 *)child + 0xA);
    if (player == 0) {
        return 0;
    }
    gMoveId->childInfo[player - 1] = DWCi_MOV_MBP_GetChildInfo(player);
    return 1;
}
