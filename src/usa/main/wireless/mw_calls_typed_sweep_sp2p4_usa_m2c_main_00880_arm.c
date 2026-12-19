/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetMpConfig main_0201eb90_usa_m2c_sweep_sp2p4_byte
#define MpStepMeasureChannels main_0201f6f8_usa_m2c_sweep_sp2p4_natural
#define GetMpParentPacketSize target_0201d3ec
#define GetMpChildPacketSize target_0201d454
#define WM_GetDispersionBeaconPeriod target_0209eb6c
#define WM_GetNextTgid target_0209ede8
#define MpAssertFailed target_0201856c
#define ResetMpParentParam target_0201e9c0
#define ResetMpConnections target_0201eb10
#define MI_CpuCopy8 target_020956d8
#define MeasureNextChannel target_0201f3d4
#define RaiseMpError target_0201ef74
/* NAMES END */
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
