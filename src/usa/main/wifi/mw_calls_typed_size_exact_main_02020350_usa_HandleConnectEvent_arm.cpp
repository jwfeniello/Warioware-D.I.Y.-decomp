/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleConnectEvent main_02020350_usa_HandleConnectEvent
#define SetMpConnection target_0201f248
#define RaiseMpError target_0201ef74
#define FailMpStep target_0201ef1c
#define CompleteMpStep target_0201eef0
/* NAMES END */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
#include "wwdiy/transfer_worker.h"

/* Fields of the wireless session object CMpMgr (MpMgr in
 * wwdiy/multiplayer.h, which does not name them yet). */
#define CHANNEL_CONNECT_RETRY(c) ((c)[0x1c91])   /* set to try the connection again */
#define CHANNEL_CONNECT_TRIES(c) ((c)[0x1c92])
#define CHANNEL_AID(c) ((c)[0x17c9])             /* association ID from the parent */
#define CHANNEL_PARENT_MAC(c) ((c) + 0x17cc)
#define MAX_CONNECT_TRIES 4
#define CHANNEL_EVENT_CONNECT 5

extern "C" void RaiseMpError(u8 *, int);
extern "C" void FailMpStep(u8 *, int);
extern "C" void CompleteMpStep(u8 *, int);
extern "C" void SetMpConnection(u8 *, int, u32, void *, void *);
/* Puts the channel in state `state` and flags the connect event as pending. */
#define FAIL(channel, state) do { RaiseMpError(channel, state); FailMpStep(channel, CHANNEL_EVENT_CONNECT); } while (0)

/* WM_StartConnect callback of the wireless channel (child side). A parent
 * that is full is tried again up to MAX_CONNECT_TRIES times; other errors
 * end in channel states 2-5. On CONNECTED the association ID and the
 * parent's MAC address are stored; a disconnection clears the slot. */
extern "C" void HandleConnectEvent(u8 *channel, TransferWmConnectResult *result)
{
    u16 status = result->errcode;
    if (status != TRANSFER_WM_ERROR_SUCCESS) {
        switch (status) {
        case TRANSFER_WM_ERROR_OVER_MAX_ENTRY:
            if (CHANNEL_CONNECT_TRIES(channel) < MAX_CONNECT_TRIES) {
                CHANNEL_CONNECT_RETRY(channel) = 1;
                return;
            }
            FAIL(channel, 2);
            return;
        case TRANSFER_WM_ERROR_NO_ENTRY:
            FAIL(channel, 3);
            return;
        case TRANSFER_WM_ERROR_FAILED:
            FAIL(channel, 3);
            return;
        default:
            FAIL(channel, 5);
            return;
        }
    }
    switch (result->state) {
    case TRANSFER_WM_STATE_BEACON_LOST:
        return;
    case TRANSFER_WM_STATE_CONNECTED:
        CHANNEL_AID(channel) = (u8)result->aid;
        CompleteMpStep(channel, CHANNEL_EVENT_CONNECT);
        SetMpConnection(channel, 1, 0, CHANNEL_PARENT_MAC(channel), result->macAddress);
        return;
    case TRANSFER_WM_STATE_CONNECT_START:
        return;
    case TRANSFER_WM_STATE_DISCONNECTED:
        SetMpConnection(channel, 0, CHANNEL_AID(channel), 0, 0);
        FAIL(channel, 4);
        return;
    case TRANSFER_WM_STATE_DISCONNECTED_FROM_MYSELF:
        SetMpConnection(channel, 0, CHANNEL_AID(channel), 0, 0);
        return;
    default:
        FAIL(channel, 5);
        return;
    }
}
