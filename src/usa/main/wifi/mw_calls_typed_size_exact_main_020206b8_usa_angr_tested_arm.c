/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleStartParentEvent main_020206b8_usa_angr
#define SetMpConnection target_0201f248
#define CompleteMpStep target_0201eef0
#define FailMpStep target_0201ef1c
#define RaiseMpError target_0201ef74
/* NAMES END */
typedef unsigned int u32;
#define NULL 0
#include "wwdiy/transfer_worker.h"

#define CHANNEL_STATE_ERROR 5
#define CHANNEL_EVENT_PARENT 9
#define CHANNEL_EVENT_PARENT_FAILED 11

extern int CompleteMpStep(unsigned int, int);
extern int FailMpStep(unsigned int, int);
extern int RaiseMpError(unsigned int, int, unsigned int, TransferWmParentResult *);
extern int SetMpConnection(unsigned int, int, unsigned int, void *, void *);

/* WM_StartParent callback of the wireless channel (parent side). A child
 * that connects is stored in the slot of its association ID with its MAC
 * address and data; a child that leaves clears its slot. PARENT_START
 * completes the parent event; an error puts the channel in its error
 * state. The channel is passed as an integer, as the matched code has it. */
void HandleStartParentEvent(unsigned int channel, TransferWmParentResult *result, unsigned int unused)
{
    if (result->errcode)
    {
        RaiseMpError(channel, CHANNEL_STATE_ERROR, unused, result);
        FailMpStep(channel, CHANNEL_EVENT_PARENT_FAILED);
        return;
    }
    switch (result->state)
    {
    case TRANSFER_WM_STATE_CONNECTED:
        SetMpConnection(channel, 1, result->aid, result->ssid, result->macAddress);
        break;
    case TRANSFER_WM_STATE_DISCONNECTED:
        SetMpConnection(channel, 0, result->aid, NULL, NULL);
        break;
    case TRANSFER_WM_STATE_DISCONNECTED_FROM_MYSELF:
        SetMpConnection(channel, 0, result->aid, NULL, NULL);
        break;
    case TRANSFER_WM_STATE_PARENT_START:
        CompleteMpStep(channel, CHANNEL_EVENT_PARENT);
        break;
    case TRANSFER_WM_STATE_BEACON_SENT:
        break;
    }
}
