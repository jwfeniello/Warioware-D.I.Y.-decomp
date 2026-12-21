#include "wwdiy/nitro_libs.h"

/* A stream player of the sound archive. */
typedef struct SndArcStreamPlayer {
    u8 stream[0x110];              /* 0x000 the stream itself */
    s32 fileOpen : 1;              /* 0x110 */
    s32 playing : 1;
    u8 unused114[0x0C];
    s32 channelUsers;              /* 0x120 times the channels were allocated */
    u8 unused124[0x4C];
    void (*closeFile)(struct SndArcStreamPlayer *player); /* 0x170 */
} SndArcStreamPlayer;
NITRO_FIELD(SndArcStreamPlayer, channelUsers, 0x120);

typedef struct SndArcStrmWork {
    u8 unused00[4];
    struct StreamThread *thread;   /* 0x04 */
} SndArcStrmWork;

typedef struct StreamThread {
    u8 unused00[0x4C8];
    OSMutex mutex;                 /* 0x4C8 */
} StreamThread;

typedef struct SndOutputEffect {
    u32 type;                      /* 0x00 0 normal, 1 surround, 2 headphones, 3 mono */
} SndOutputEffect;

#define SND_EFFECT_SURROUND 1
#define SND_SAMPLE_RATE 32000

extern SndArcStrmWork gSndArcStrmWork;
extern OSMutex gSndArcStrmMutex;
extern SndOutputEffect gSndOutputEffect;

extern void NNS_SndStrmFreeChannel(void *stream);
extern void NNS_SndStrmStop(void *stream);
extern BOOL NNS_SndCaptureStartEffect(void *buffer, u32 size, int format, int sampleRate, int parts,
                                      void (*callback)(), void *arg);
extern void NNS_SndCaptureStopEffect(void);
extern void sndarc_stream_ShutdownPlayer(SndArcStreamPlayer *player);
extern void NNS_SndCaptureChangeOutputEffect(u32 type);
extern void EffectCallback();
extern void OS_LockMutex(OSMutex *mutex);
extern void OS_UnlockMutex(OSMutex *mutex);
extern void SNDi_SetSurroundDecay(int decay);

/* Gives the channels of a stream player back once nobody uses them. */
void sndarc_stream_FreeChannel(SndArcStreamPlayer *player) {
    if (player->channelUsers == 0) {
        return;
    }
    player->channelUsers--;
    if (player->channelUsers != 0) {
        return;
    }
    NNS_SndStrmFreeChannel(player);
}

/* Sends all sound through a capture and changes it on the way: `type` is
 * surround, headphones or mono. */
BOOL NNS_SndCaptureStartOutputEffect(void *buffer, u32 size, u32 type) {
    NNS_SndCaptureChangeOutputEffect(type);
    return NNS_SndCaptureStartEffect(buffer, size, 0, SND_SAMPLE_RATE, 2, EffectCallback, &gSndOutputEffect);
}

/* Ends a stream at once and closes its file, with the stream thread held off. */
void sndarc_stream_ForceStopStrm(SndArcStreamPlayer *player) {
    OS_LockMutex(&gSndArcStrmMutex);
    if (gSndArcStrmWork.thread != NULL) {
        OS_LockMutex(&gSndArcStrmWork.thread->mutex);
    }
    if (player->playing) {
        NNS_SndStrmStop(player);
    }
    if (player->fileOpen) {
        player->closeFile(player);
    }
    sndarc_stream_ShutdownPlayer(player);
    OS_UnlockMutex(&gSndArcStrmMutex);
    if (gSndArcStrmWork.thread != NULL) {
        OS_UnlockMutex(&gSndArcStrmWork.thread->mutex);
    }
}

/* Ends the output effect. */
void NNS_SndCaptureStopOutputEffect(void) {
    if (gSndOutputEffect.type == SND_EFFECT_SURROUND) {
        SNDi_SetSurroundDecay(0);
    }
    NNS_SndCaptureStopEffect();
}

/* One frame of a fader. */
void NNSi_SndFaderUpdate(SndFader *fader) {
    if (fader->counter < fader->frames) {
        fader->counter++;
    }
}

BOOL NNSi_SndFaderIsFinished(SndFader *fader) {
    if (fader->counter >= fader->frames) {
        return TRUE;
    }
    return FALSE;
}
