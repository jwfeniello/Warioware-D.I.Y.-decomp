/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NNSi_SndPlayerStartSeq main_0208c71c_usa_context
#define NNS_SndStrmStop main_0208cb70_usa_context
#define InitPlayer target_0208c834
#define stream_ForceStopStrm target_0208cbf8
#define SND_PrepareSeq target_02095ec4
#define SND_SetTrackAllocatableChannel target_02095fac
#define SND_GetCurrentCommandTag target_0209681c
/* NAMES END */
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
