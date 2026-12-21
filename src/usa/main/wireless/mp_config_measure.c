#include "wwdiy/multiplayer_calls.h"

short GetMpParentPacketSize(MpSRMgr *manager);
short GetMpChildPacketSize(MpSRMgr *manager);
short WM_GetDispersionBeaconPeriod(void);
short WM_GetNextTgid(void);

/* The configuration of the session; it can only be changed before the
 * buffers are allocated. */
void *GetMpConfig(MpMgr *session)
{
    if (session->wmBuffer != 0) {
        MpAssertFailed(0x1A8F);
    }
    return &session->ggid;
}

/* Step from IDLE to CHANNEL_CHOSEN, the first one of a parent: fills in
 * WM's parent parameters (the beacon's game info, the packet sizes) and
 * starts measuring how busy the channels are, from channel 1 on.
 * HandleMeasureChannelResult chooses the best one. */
int MpStepMeasureChannels(MpMgr *session)
{
    unsigned short channel = 1;
    MpParentParam *param;

    ResetMpParentParam(session);
    ResetMpConnections(session);
    param = (MpParentParam *)session->parentParam;
    MI_CpuCopy8(session->gameInfo, session->wmGameInfo, MP_GAME_INFO_SIZE);
    param->userGameInfo = session->wmGameInfo;
    param->userGameInfoLength = MP_GAME_INFO_SIZE;
    param->ggid = session->ggid;
    param->tgid = WM_GetNextTgid();
    param->entryFlag = session->field1A60;
    param->maxEntry = session->field24;
    param->multiBootFlag = 0;
    param->keySharing = 0;
    param->beaconPeriod = WM_GetDispersionBeaconPeriod();
    param->channel = 0;
    param->parentMaxSize = GetMpParentPacketSize(session->srMgr);
    param->childMaxSize = GetMpChildPacketSize(session->srMgr);
    session->field17C9 = MP_PARENT_AID;
    session->bestBusyRatio = 101;            /* worse than any (percent) */
    session->bestChannels = 0;
    if (MeasureNextChannel(session, &channel) == 0) {
        if (channel > 16) {
            MpAssertFailed(0x1ECC);
        }
        RaiseMpError(session, MP_ERROR_WM_FAILED);
        return MP_STEP_FAILED;
    }
    return MP_STEP_WAITING;
}
