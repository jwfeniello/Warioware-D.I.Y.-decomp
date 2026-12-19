/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_MOV_WH_StateInStartParentMP ov030_0224008c_usa_m2c_sweep_sp2p4_natural
#define DWCi_MOV_WH_StateInEndChildKeyShare ov030_0224038c_usa_m2c_sweep_sp2p4_natural
#define DWCi_MOVInit ov030_02240e34_usa_m2c_sweep_sp2p4_byte
#define gMoveId target_022557cc
#define gMovWh target_022557c4
#define DWCi_MOV_WH_ChangeSysState target_0223fcd0
#define DWCi_MOV_WH_SetError target_0223fd4c
#define OS_GetTick target_02094654
#define WM_StartMP target_0209f8ac
#define DWCi_MOV_WH_StateOutStartParentMP target_02240124
#define WM_EndKeySharing target_020a0828
#define DWCi_MOV_MBP_MemInit target_0223effc
#define Parent_InitDataShare target_022419e4
#define DWCi_BACKUPlRead target_02214570
#define DWCi_SETTINGlGetMemMap target_0223cddc
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Starts the exchange of data with the children. */
int DWCi_MOV_WH_StateInStartParentMP(void)
{
    int error;

    if (gMovWh.work->state - MOV_WH_CONNECTED <= 2U) {
        return 1;
    }
    DWCi_MOV_WH_ChangeSysState(MOV_WH_CONNECTED);
    error = WM_StartMP(DWCi_MOV_WH_StateOutStartParentMP, gMovWh.work->recvBuffer, (u16)gMovWh.work->recvBufferSize,
                       gMovWh.work->sendBuffer, (u16)gMovWh.work->sendBufferSize, 1);
    if (error == WM_ERRCODE_OPERATING) {
        return 1;
    }
    DWCi_MOV_WH_SetError(error);
    return 0;
}

/* Ends the key sharing, if there is one. */
int DWCi_MOV_WH_StateInEndChildKeyShare(void)
{
    int error;

    if (gMovWh.work->state != MOV_WH_KEYSHARING) {
        return 0;
    }
    DWCi_MOV_WH_ChangeSysState(MOV_WH_BUSY);
    error = WM_EndKeySharing(gMovWh.work->keySharing);
    if (error == WM_ERRCODE_OPERATING) {
        return 1;
    }
    DWCi_MOV_WH_SetError(error);
    return 0;
}

/* Gets everything ready to send the user ID: `game` describes the program the
 * other DS downloads; the settings to send are this DS's own. The two reads
 * of the clock are not used. */
void DWCi_MOVInit(MoveIdWork *work, const MbGame *game)
{
    gMoveId = work;
    DWCi_MOV_MBP_MemInit((MovMbpWork *)work->parent);
    gMoveId->tgid = 0;
    gMoveId->channel = 0;
    gMoveId->state = MOVE_ID_READY;
    gMoveId->prevState = MOVE_ID_READY;
    gMoveId->timer = 0;
    Parent_InitDataShare();
    gMoveId->game.romFilePath = game->romFilePath;
    gMoveId->game.gameName = game->gameName;
    gMoveId->game.gameIntroduction = game->gameIntroduction;
    gMoveId->game.iconCharPath = game->iconCharPath;
    gMoveId->game.iconPalettePath = game->iconPalettePath;
    gMoveId->game.ggid = game->ggid;
    gMoveId->maxPlayers = game->maxPlayers;
    gMoveId->game.maxPlayers = 2;
    OS_GetTick();
    DWCi_BACKUPlRead(gMoveId->backupPages);
    OS_GetTick();
    gMoveId->sendData = DWCi_SETTINGlGetMemMap();
}
