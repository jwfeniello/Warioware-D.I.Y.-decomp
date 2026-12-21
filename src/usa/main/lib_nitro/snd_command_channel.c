#include "wwdiy/nitro_libs.h"

extern void PushCommand_impl(int command, u32 value0, u32 value1, u32 value2, u32 value3);
extern u32 OS_DisableInterrupts(void);
extern u32 OS_RestoreInterrupts(u32 state);
extern SndCommandWork gSndCommandWork;

/* The tag the commands pushed last have, or will get when they are sent.
 * Waiting for it (SND_WaitForCommandProc) waits for all of them. */
u32 SND_GetCurrentCommandTag(void) {
    u32 state = OS_DisableInterrupts();
    u32 tag;

    if (gSndCommandWork.reserveList == NULL) {
        tag = gSndCommandWork.finishedTag;
    } else {
        tag = gSndCommandWork.currentTag;
    }
    OS_RestoreInterrupts(state);
    return tag;
}

/* Gives hardware channels back to the sound driver. */
void SND_UnlockChannel(u32 channels, u32 flags) {
    PushCommand_impl(SND_COMMAND_UNLOCK_CHANNEL, channels, flags, 0, 0);
}

/* The SND_Invalidate... commands end everything that uses sequences, banks or
 * waves in [start, end), because that memory is given up. */

void SND_InvalidateSeqData(void *start, void *end) {
    PushCommand_impl(SND_COMMAND_INVALIDATE_SEQ, (u32)start, (u32)end, 0, 0);
}

void SND_InvalidateBankData(void *start, void *end) {
    PushCommand_impl(SND_COMMAND_INVALIDATE_BANK, (u32)start, (u32)end, 0, 0);
}

/* Takes hardware channels away from the sound driver. */
void SND_LockChannel(u32 channels, u32 flags) {
    PushCommand_impl(SND_COMMAND_LOCK_CHANNEL, channels, flags, 0, 0);
}

void SND_InvalidateWaveData(void *start, void *end) {
    PushCommand_impl(SND_COMMAND_INVALIDATE_WAVE, (u32)start, (u32)end, 0, 0);
}

/* Whether the ARM7 has worked off the list with this tag. Tags run on past
 * the largest number, so the distance decides. */
BOOL SND_IsFinishedCommandTag(u32 tag) {
    u32 state = OS_DisableInterrupts();
    BOOL finished;

    if (tag > gSndCommandWork.finishedTag) {
        if (tag - gSndCommandWork.finishedTag < 0x80000000) {
            finished = FALSE;
        } else {
            finished = TRUE;
        }
    } else {
        if (gSndCommandWork.finishedTag - tag < 0x80000000) {
            finished = TRUE;
        } else {
            finished = FALSE;
        }
    }
    OS_RestoreInterrupts(state);
    return finished;
}
