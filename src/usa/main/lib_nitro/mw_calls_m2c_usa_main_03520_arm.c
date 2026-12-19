/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NNS_SndStrmFreeChannel main_0208caf4_usa_m2c
#define NNSi_SndPlayerFreeSeqPlayer main_0208c710_usa_m2c
#define NNS_SndCaptureStopEffect main_0208cd48_usa_m2c
#define player_ForceStopSeq main_0208c920_usa_m2c
#define player_ShutdownPlayer target_0208c9c0
#define gSndCaptureWork target_021d32f4
#define NNS_SndUnlockChannel target_0208c058
#define NNSi_SndCaptureStop target_0208d180
#define SND_StopSeq target_02095ea4
#define SND_SetPlayerVolume target_02095f44
/* NAMES END */
#include "wwdiy/nitro_libs.h"

extern void NNS_SndUnlockChannel(u32 channels);
extern void player_ShutdownPlayer(SndSeqPlayer *player);
extern void NNSi_SndCaptureStop(void);
extern void SND_StopSeq(int playerNo);
extern void SND_SetPlayerVolume(int playerNo, int volume);

#define SND_VOLUME_SILENT (-723)   /* in 1/10 decibels */

typedef struct SndStreamChannels {
    u8 unused00[0x44];
    u32 channels;                  /* 0x44 bit per channel taken */
    s32 channelCount;              /* 0x48 */
} SndStreamChannels;

/* Gives back the channels of a stream. */
void NNS_SndStrmFreeChannel(SndStreamChannels *stream) {
    if (stream->channels == 0) {
        return;
    }
    NNS_SndUnlockChannel(stream->channels);
    stream->channels = 0;
    stream->channelCount = 0;
}

/* Gives back a sequence player that was never started. */
void NNSi_SndPlayerFreeSeqPlayer(SndSeqPlayer *player) {
    player_ShutdownPlayer(player);
}

typedef struct SndCaptureWork {
    u8 unused00[0x48];
    BOOL active;                   /* 0x48 */
    s32 type;                      /* 0x4C 0 reverb, 1 effect, 2 sampling */
} SndCaptureWork;
extern SndCaptureWork gSndCaptureWork;

/* Ends the capture if it runs for an output effect. */
void NNS_SndCaptureStopEffect(void) {
    if (!gSndCaptureWork.active) {
        return;
    }
    if (gSndCaptureWork.type != 1) {
        return;
    }
    NNSi_SndCaptureStop();
}

/* Ends a sequence at once. One that is fading out is muted first. */
void player_ForceStopSeq(SndSeqPlayer *player) {
    if (player->status == 2) {
        SND_SetPlayerVolume(player->playerNo, SND_VOLUME_SILENT);
    }
    SND_StopSeq(player->playerNo);
    player_ShutdownPlayer(player);
}
