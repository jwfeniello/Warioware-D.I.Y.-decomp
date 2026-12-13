/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleChildStartMPEvent main_020204f4_usa_HandleDisconnectEvent
#define RaiseMpError target_0201ef74
#define FailMpStep target_0201ef1c
#define CompleteMpStep target_0201eef0
#define CloseConnectionSlot target_0201f2f0
/* NAMES END */
typedef unsigned char u8; typedef unsigned short u16;
#include "wwdiy/transfer_worker.h"

#define CHANNEL_STATE_ERROR 5
#define CHANNEL_EVENT_MP 6

extern "C" void RaiseMpError(u8 *, int);
extern "C" void FailMpStep(u8 *, int);
extern "C" void CompleteMpStep(u8 *, int);
extern "C" void CloseConnectionSlot(u8 *, int);

/* WM_StartMP callback of the wireless channel on the child side (the
 * states are the child's MP_IND / MPACK_IND; the name "disconnect" is
 * probably wrong). Timeouts, bad poll bitmaps and failed sends are
 * ignored; other errors and unexpected states put the channel in its
 * error state. MP_START completes the MP event. */
extern "C" void HandleChildStartMPEvent(u8 *channel, TransferWmMPResult *result)
{
    u16 status = result->errcode;
    if (status != TRANSFER_WM_ERROR_SUCCESS) {
        switch (status) {
        case TRANSFER_WM_ERROR_TIMEOUT: return;
        case TRANSFER_WM_ERROR_INVALID_POLLBITMAP: return;
        case TRANSFER_WM_ERROR_SEND_FAILED: return;
        }
        RaiseMpError(channel, CHANNEL_STATE_ERROR);
        FailMpStep(channel, CHANNEL_EVENT_MP);
        return;
    }
    switch (result->state) {
    case TRANSFER_WM_STATE_MP_START:
        CompleteMpStep(channel, CHANNEL_EVENT_MP);
        CloseConnectionSlot(channel, 1);
        return;
    case TRANSFER_WM_STATE_MP_IND:
        return;
    case TRANSFER_WM_STATE_MPACK_IND:
        return;
    case TRANSFER_WM_STATE_DISCONNECTED_FROM_MYSELF:
        break;
    }
    RaiseMpError(channel, CHANNEL_STATE_ERROR);
    FailMpStep(channel, CHANNEL_EVENT_MP);
}
