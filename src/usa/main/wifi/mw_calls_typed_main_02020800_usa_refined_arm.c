/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleParentStartMPEvent main_02020800_usa_refined
#define FailMpStep target_0201ef1c
#define RaiseMpError target_0201ef74
#define CompleteMpStep target_0201eef0
#define CloseConnectionSlot target_0201f2f0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/transfer_worker.h"

#define CHANNEL_STATE_ERROR 5
#define CHANNEL_EVENT_PARENT_MP 10

M2C_UNK CompleteMpStep();
M2C_UNK FailMpStep();
M2C_UNK RaiseMpError();
M2C_UNK CloseConnectionSlot();

/* WM_StartMP callback of the wireless channel on the parent side
 * (MPEND_IND is the parent's end-of-sequence state). MP_START completes
 * the event; any error or other state puts the channel in its error
 * state. */
void HandleParentStartMPEvent(void *channel, TransferWmMPResult *result) {
    u16 state;

    if (result->errcode != TRANSFER_WM_ERROR_SUCCESS) {
        RaiseMpError(channel, CHANNEL_STATE_ERROR);
        FailMpStep(channel, CHANNEL_EVENT_PARENT_MP);
        return;
    }
    state = result->state;
    switch (state) {
    case TRANSFER_WM_STATE_MP_START:
        CompleteMpStep(channel, CHANNEL_EVENT_PARENT_MP);
        CloseConnectionSlot(channel, 1);
        return;
    case TRANSFER_WM_STATE_MPEND_IND:
        return;
    default:
        RaiseMpError(channel, CHANNEL_STATE_ERROR);
        FailMpStep(channel, CHANNEL_EVENT_PARENT_MP);
        return;
    }
}
