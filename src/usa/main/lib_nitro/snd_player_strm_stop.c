#include "wwdiy/nitro_libs.h"

extern void InitPlayer(SndSeqPlayer *player);
extern void stream_ForceStopStrm(void *stream);
extern void SND_PrepareSeq(int playerNo, void *sequence, u32 offset, void *bank);
extern void SND_SetTrackAllocatableChannel(int playerNo, u32 trackMask, u32 channels);
extern u32 SND_GetCurrentCommandTag(void);

/* Hands a sequence to the ARM7, limited to the channels its player may use. */
void NNSi_SndPlayerStartSeq(SndSeqPlayer *sequence, void *data, u32 offset, void *bank) {
    SndPlayer *player = sequence->player;

    SND_PrepareSeq(sequence->playerNo, data, offset, bank);
    if (player->allocatableChannels != 0) {
        SND_SetTrackAllocatableChannel(sequence->playerNo, 0xFFFF, player->allocatableChannels);
    }
    InitPlayer(sequence);
    sequence->commandTag = SND_GetCurrentCommandTag();
    sequence->startFlag = TRUE;
    sequence->status = 1;
}

typedef struct SndStream {
    u8 unused00[0x24];
    s32 active : 1;                /* 0x24 */
} SndStream;

/* Ends a stream if it plays. */
void NNS_SndStrmStop(SndStream *stream) {
    if (!stream->active) {
        return;
    }
    stream_ForceStopStrm(stream);
}
