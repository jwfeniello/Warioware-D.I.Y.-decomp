/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleMeasureChannelResult main_0201fc80_usa_optimizer_match
#define FailMpStep target_0201ef1c
#define CompleteMpStep target_0201eef0
#define MeasureNextChannel target_0201f3d4
#define MpAssertFailed target_0201856c
#define RaiseMpError target_0201ef74
/* NAMES END */
#include "wwdiy/multiplayer.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

/* The callback data of WM_MeasureChannel (WMMeasureChannelCallback). */
struct MeasureResult {
    u16 apiid;
    u16 errcode;      /* 0x02 */
    u16 wlCmdID;
    u16 wlResult;
    u16 channel;      /* 0x08 */
    u16 ccaBusyRatio; /* 0x0A */
};
/* WMParentParam.channel, at MpMgr.parentParam + 0x32. */
struct ParentParamChannel {
    u8 pad[0x32];
    u16 channel;
};
s32 MeasureNextChannel(MpMgr *, u16 *);
void MpAssertFailed(s32);
/* CompleteMpStep (0x0201eef0) ends the step in flight to `state`
 * (stepDone); FailMpStep (0x0201ef1c) also marks it failed. */
void CompleteMpStep(MpMgr *, s32 state);
void FailMpStep(MpMgr *, s32 state);
void RaiseMpError(MpMgr *, s32);

/* WM_MeasureChannel callback (through Wireless_HandleChannelEvent) of the
 * step to MP_STATE_CHANNEL_CHOSEN. Keeps the lowest busy ratio and the
 * channels that had it, then measures the next allowed channel. After the
 * last channel, picks one of the least busy channels, starting the round
 * robin at nextChannel, writes it to the parent parameters and ends the
 * step. An error fails the step with MP_ERROR_WM_FAILED. */
void HandleMeasureChannelResult(MpMgr *session, struct MeasureResult *result) {
    u16 channel;
    int i;
    u16 busyRatio;
    u16 best;
    u16 chosen;
    u8 index;

    if (result->errcode != 0) {
        RaiseMpError(session, MP_ERROR_WM_FAILED);
        FailMpStep(session, MP_STATE_CHANNEL_CHOSEN);
        return;
    }
    channel = result->channel;
    busyRatio = result->ccaBusyRatio;
    best = session->bestBusyRatio;
    if ((u32) best > (u32) busyRatio) {
        session->bestBusyRatio = busyRatio;
        session->bestChannels = 1 << (channel - 1);
    } else if (best == busyRatio) {
        session->bestChannels |= (u16) (1 << (channel - 1));
    }
    channel += 1;
    if (MeasureNextChannel(session, &channel) == 0) {
        if ((u32) channel > 0x10U) {
            index = session->nextChannel;
            chosen = 0;
            if (session->bestChannels == 0) {
                MpAssertFailed(0x2133);
            }
            for (i = 0; i < 0x10; i++, index++) {
                if ((u32) index >= 0x10U) {
                    index = 0;
                }
                if (session->bestChannels & (1 << index)) {
                    chosen = index + 1;
                    break;
                }
            }
            session->nextChannel = index + 1;
            if (session->nextChannel >= 0x10U) {
                session->nextChannel = 0;
            }
            ((struct ParentParamChannel *) session->parentParam)->channel = chosen;
            CompleteMpStep(session, MP_STATE_CHANNEL_CHOSEN);
            return;
        }
        FailMpStep(session, MP_STATE_CHANNEL_CHOSEN);
    }
}
