#include "wwdiy/nitro_libs.h"

/* The build links calls inside this file by address, so they need a name of
 * their own. */
#define sndmain_EndSleep_call target_0208c004

extern void NNSi_SndInitResourceMgr(void);
extern void NNSi_SndPlayerInit(void);
extern void NNSi_SndPlayerStopSeq(SndSeqPlayer *player, int fadeFrames);
extern void NNSi_SndPlayerPause(SndSeqPlayer *player, BOOL pause);
extern void NNSi_SndCaptureInit(void);
extern void NNSi_SndCaptureEndSleep(void);
extern void SND_LockChannel(u32 channels, u32 flags);
extern void SND_UnlockChannel(u32 channels, u32 flags);
extern void SND_SetMasterVolume(int volume);
extern void SND_Init(void);
extern void sndmain_BeginSleep(void);

/* What parts of the sound hardware are taken, one bit each. */
typedef struct SndLockedResources {
    u32 captures;                  /* 0x00 */
    u32 alarms;                    /* 0x04 */
    u32 channels;                  /* 0x08 */
} SndLockedResources;
extern SndLockedResources gSndLockedResources;

/* A function to run before or after the DS sleeps. */
typedef struct PMSleepCallback {
    void (*function)(void *arg);   /* 0x00 */
    void *arg;                     /* 0x04 */
    struct PMSleepCallback *next;  /* 0x08 */
} PMSleepCallback;

extern void PM_PrependPreSleepCallback(PMSleepCallback *callback);
extern void PM_AppendPostSleepCallback(PMSleepCallback *callback);

typedef struct SndMainWork {
    s8 unk00;                      /* 0x00 */
    u8 unused01[3];
    s32 unk04;                     /* 0x04 */
    u8 unused08[4];
    BOOL initialized;              /* 0x0C */
    PMSleepCallback beforeSleep;   /* 0x10 */
    PMSleepCallback afterSleep;    /* 0x1C */
} SndMainWork;
extern SndMainWork gSndMainWork;
extern PMSleepCallback gSndBeginSleepCallback; /* gSndMainWork.beforeSleep */
extern PMSleepCallback gSndEndSleepCallback;   /* gSndMainWork.afterSleep */

void NNS_SndFreeAlarm(int alarm) {
    gSndLockedResources.alarms &= ~(1 << alarm);
}

/* Gives channels back to the sound driver. */
void NNS_SndUnlockChannel(u32 channels) {
    if (channels == 0) {
        return;
    }
    SND_UnlockChannel(channels, 0);
    gSndLockedResources.channels &= ~channels;
}

/* Pauses a sequence or lets it run on. */
void NNS_SndPlayerPause(SndHandle *handle, BOOL pause) {
    NNSi_SndPlayerPause(handle->player, pause);
}

void NNS_SndUnlockCapture(u32 captures) {
    gSndLockedResources.captures &= ~captures;
}

/* Keeps channels from the sound driver. FALSE when one is taken already. */
BOOL NNS_SndLockChannel(u32 channels) {
    if (channels == 0) {
        return TRUE;
    }
    if (channels & gSndLockedResources.channels) {
        return FALSE;
    }
    SND_LockChannel(channels, 0);
    gSndLockedResources.channels |= channels;
    return TRUE;
}

/* Volume of everything, 0 to 127. */
void NNS_SndSetMasterVolume(int volume) {
    SND_SetMasterVolume(volume);
}

/* Fades a sequence out and ends it. */
void NNS_SndPlayerStopSeq(SndHandle *handle, int fadeFrames) {
    NNSi_SndPlayerStopSeq(handle->player, fadeFrames);
}

void sndmain_EndSleep_call(void);

/* Starts the sound library: the driver, the sleep callbacks, the resources,
 * captures and players. */
void NNS_SndInit(void) {
    if (gSndMainWork.initialized) {
        return;
    }
    gSndMainWork.initialized = TRUE;
    SND_Init();
    gSndMainWork.beforeSleep.function = (void (*)(void *))sndmain_BeginSleep;
    gSndMainWork.beforeSleep.arg = NULL;
    gSndMainWork.afterSleep.function = (void (*)(void *))sndmain_EndSleep_call;
    gSndMainWork.afterSleep.arg = NULL;
    PM_PrependPreSleepCallback(&gSndBeginSleepCallback);
    PM_AppendPostSleepCallback(&gSndEndSleepCallback);
    NNSi_SndInitResourceMgr();
    NNSi_SndCaptureInit();
    NNSi_SndPlayerInit();
    gSndMainWork.unk00 = -1;
    gSndMainWork.unk04 = 1;
}

/* Runs after the DS slept. */
void sndmain_EndSleep(void) {
    NNSi_SndCaptureEndSleep();
}

/* Takes sound captures. FALSE when one is taken already. */
BOOL NNS_SndLockCapture(u32 captures) {
    if (captures & gSndLockedResources.captures) {
        return FALSE;
    }
    gSndLockedResources.captures |= captures;
    return TRUE;
}
