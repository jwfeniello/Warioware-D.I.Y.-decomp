/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OS_IsRunOnEmulator main_02093934_usa_call
#define OS_GetConsoleType main_0209393c_usa_body
#define OS_InitMessageQueue main_02093954_usa
#define OS_InitMutex main_02093bcc_usa
#define OSi_UnlockAllMutex main_02093cc4_usa_call
#define OS_GetArenaHi main_02094058_usa_body
#define OS_GetArenaLo main_0209406c_usa_body
#define OS_IsTickAvailable main_020945dc_usa
#define OS_GetTickLo main_020946f4_usa_body
#define OS_IsAlarmAvailable main_020947d0_usa
#define OS_CreateAlarm main_020947e0_usa
#define MI_SetWramBank main_02094edc_usa
#define MI_StopAllDma main_02095308_usa_call
#define MI_HBlankDmaCopy32 main_02095408_usa_call
#define MI_HBlankDmaCopy16 main_02095468_usa_call
#define MI_Init main_02095e8c_usa_call
#define SND_CountWaitingCommand main_02096910_usa_call
#define snd_command_PxiFifoCallback main_0209692c_usa_call
#define snd_command_InitPXI main_02096950_usa_call
#define snd_command_RequestCommandProc main_020969b0_usa_call
#define SNDi_IncAlarmId main_02096a90_usa_call
#define SND_GetPlayerStatus main_02096b24_usa_call
#define SNDi_GetFinishedCommandTag main_02096b50_usa_call
#define SND_GetWaveDataCount main_02096fe0_usa
#define MI_StopDma target_0209528c
#define gSndSharedWork target_021d6560
#define MIi_DmaSetParams target_01ffe0c0
#define DC_InvalidateRange target_02093df0
#define MI_WaitDma target_02095224
#define MIi_CheckAnotherAutoDMA target_02095330
#define MIi_CheckDma0SourceAddress target_020953b4
#define OSi_RemoveMutexLinkFromQueue target_02092e48
#define OS_WakeupThread target_02093474
#define OS_DisableInterrupts target_02094b6c
#define OS_RestoreInterrupts target_02094b80
#define SVC_WaitByLoop target_02094bdc
#define SND_CountFreeCommand target_02096898
#define SND_CountReservedCommand target_020968d4
#define IsCommandAvailable target_02096a20
#define SNDi_CallAlarmHandler target_02096ae0
#define PXI_SetFifoRecvCallback target_02097164
#define PXI_IsCallbackReady target_020971b0
#define PXI_SendWordByFifo target_020971d4
#define gOSConsoleType target_020c7cc0
#define gOSTickAvailable target_021d49b4
#define gOSAlarmAvailable target_021d49c4
#define gSndAlarms target_021d6500
/* NAMES END */
#include "wwdiy/nitro_libs.h"

/* The build links calls inside this file by address, so they need a name of
 * their own. */
#define MI_SetWramBank_call target_02094edc
#define snd_command_PxiFifoCallback_call target_0209692c

extern void MIi_DmaSetParams(int channel, const void *source, void *destination, u32 control);
extern OSMutex *OSi_RemoveMutexLinkFromQueue(OSMutexQueue *queue);
extern void OS_WakeupThread(OSThreadQueue *queue);
extern void DC_InvalidateRange(void *start, u32 size);
extern u32 OS_DisableInterrupts(void);
extern u32 OS_RestoreInterrupts(u32 state);
extern void SVC_WaitByLoop(u32 count);
extern void MI_WaitDma(int channel);
extern void MI_StopDma(int channel);
extern void MIi_CheckAnotherAutoDMA(int channel, u32 timing);
extern void MIi_CheckDma0SourceAddress(int channel, const void *source, u32 size, u32 direction);
extern int SND_CountFreeCommand(void);
extern int SND_CountReservedCommand(void);
extern BOOL IsCommandAvailable(void);
extern void SNDi_CallAlarmHandler(int data);
extern void PXI_SetFifoRecvCallback(int tag, void *callback);
extern BOOL PXI_IsCallbackReady(int tag, int processor);
extern int PXI_SendWordByFifo(int tag, u32 data, BOOL error);

/* ---- os ---- */

/* Never, in a final version. */
BOOL OS_IsRunOnEmulator(void) {
    return FALSE;
}

/* OS_GetConsoleType */
#define CONSOLE_NITRO 0x80000000
#define CONSOLE_FROM_CARD 0x02000000 /* started from a card, probably */
#define CONSOLE_MAIN_MEMORY_4MB 1

extern u32 gOSConsoleType;

/* The kind of DS; the final version always gives the retail one. */
u32 OS_GetConsoleType(void) {
    return gOSConsoleType = CONSOLE_NITRO | CONSOLE_FROM_CARD | CONSOLE_MAIN_MEMORY_4MB;
}

/* A ring buffer of messages between threads. */
typedef struct OSMessageQueue {
    OSThreadQueue senders;         /* 0x00 threads waiting for space */
    OSThreadQueue receivers;       /* 0x08 threads waiting for a message */
    void **messages;               /* 0x10 */
    s32 capacity;                  /* 0x14 */
    s32 first;                     /* 0x18 */
    s32 used;                      /* 0x1C */
} OSMessageQueue;

void OS_InitMessageQueue(OSMessageQueue *queue, void **messages, s32 capacity) {
    queue->senders.tail = NULL;
    queue->senders.head = NULL;
    queue->receivers.tail = NULL;
    queue->receivers.head = NULL;
    queue->messages = messages;
    queue->capacity = capacity;
    queue->first = 0;
    queue->used = 0;
}

void OS_InitMutex(OSMutex *mutex) {
    mutex->queue.tail = NULL;
    mutex->queue.head = NULL;
    mutex->owner = NULL;
    mutex->depth = 0;
}

/* Frees every mutex a thread still holds when it ends. */
void OSi_UnlockAllMutex(OSThread *thread) {
    OSMutex *mutex;

    while (thread->mutexes.head != NULL) {
        mutex = OSi_RemoveMutexLinkFromQueue(&thread->mutexes);
        mutex->depth = 0;
        mutex->owner = NULL;
        OS_WakeupThread(&mutex->queue);
    }
}

#define SHARED_ARENA_LO ((u32 *)0x027FFDA0)
#define SHARED_ARENA_HI ((u32 *)0x027FFDC4)

/* End and start of the free part of memory area `arena` (0: main memory,
 * 3: ITCM, 4: DTCM ...). */

u32 OS_GetArenaHi(int arena) {
    return SHARED_ARENA_HI[arena];
}

u32 OS_GetArenaLo(int arena) {
    return SHARED_ARENA_LO[arena];
}

extern u16 gOSTickAvailable;
extern u16 gOSAlarmAvailable;

BOOL OS_IsTickAvailable(void) {
    return gOSTickAvailable;
}

#define REG_TM0COUNTER REG16(0x04000100)

/* The low 16 bits of the system clock: 64 bus cycles a tick. */
u16 OS_GetTickLo(void) {
    return REG_TM0COUNTER;
}

BOOL OS_IsAlarmAvailable(void) {
    return gOSAlarmAvailable;
}

typedef struct OSAlarm {
    void *handler;                 /* 0x00 NULL while it is not set */
    void *arg;                     /* 0x04 */
    u32 tag;                       /* 0x08 */
} OSAlarm;

void OS_CreateAlarm(OSAlarm *alarm) {
    alarm->handler = NULL;
    alarm->tag = 0;
}

/* ---- mi ---- */

#define REG_WRAMCNT (*(volatile u8 *)0x04000247)

void MI_SetWramBank_call(u32 split);

/* Splits the shared work RAM between the CPUs; 3 gives all of it to the ARM7. */
void MI_SetWramBank(u32 split) {
    REG_WRAMCNT = split;
}

void MI_StopAllDma(void) {
    MI_StopDma(0);
    MI_StopDma(1);
    MI_StopDma(2);
    MI_StopDma(3);
}

#define DMA_ENABLE 0x80000000
#define DMA_AT_HBLANK 0x10000000
#define DMA_32BIT 0x04000000
#define DMA_REPEAT 0x02000000
#define DMA_DESTINATION_RELOAD 0x00600000
#define DMA_HBLANK_COPY (DMA_ENABLE | DMA_AT_HBLANK | DMA_REPEAT | DMA_DESTINATION_RELOAD)

/* Copies the next `size` bytes to the same registers at every HBlank, e.g. to
 * scroll each line of a background by itself. In 32 or 16 bit units. */

void MI_HBlankDmaCopy32(int channel, const void *source, void *destination, u32 size) {
    MIi_CheckAnotherAutoDMA(channel, DMA_AT_HBLANK);
    MIi_CheckDma0SourceAddress(channel, source, size, 0);
    if (size != 0) {
        MI_WaitDma(channel);
        MIi_DmaSetParams(channel, source, destination, DMA_HBLANK_COPY | DMA_32BIT | (size >> 2));
    }
}

void MI_HBlankDmaCopy16(int channel, const void *source, void *destination, u32 size) {
    MIi_CheckAnotherAutoDMA(channel, DMA_AT_HBLANK);
    MIi_CheckDma0SourceAddress(channel, source, size, 0);
    if (size != 0) {
        MI_WaitDma(channel);
        MIi_DmaSetParams(channel, source, destination, DMA_HBLANK_COPY | (size >> 1));
    }
}

void MI_Init(void) {
    MI_SetWramBank_call(3);
    MI_StopDma(0);
}

/* ---- snd ---- */

#define PXI_SOUND 7
#define PXI_ARM7 1
#define SND_COMMANDS 256

/* Commands that are on their way to the ARM7. */
int SND_CountWaitingCommand(void) {
    int freeCommands = SND_CountFreeCommand();

    return SND_COMMANDS - freeCommands - SND_CountReservedCommand();
}

/* A word from the ARM7's sound driver: an alarm went off. */
void snd_command_PxiFifoCallback(int tag, int data, BOOL error) {
    u32 state = OS_DisableInterrupts();

    SNDi_CallAlarmHandler(data);
    OS_RestoreInterrupts(state);
}

void snd_command_PxiFifoCallback_call(int tag, int data, BOOL error);

/* Opens the line to the sound driver and waits for its side. */
void snd_command_InitPXI(void) {
    PXI_SetFifoRecvCallback(PXI_SOUND, snd_command_PxiFifoCallback_call);
    if (IsCommandAvailable()) {
        while (!PXI_IsCallbackReady(PXI_SOUND, PXI_ARM7)) {
            SVC_WaitByLoop(100);
        }
    }
}

/* Asks the ARM7 to work off the commands now. */
void snd_command_RequestCommandProc(void) {
    while (PXI_SendWordByFifo(PXI_SOUND, 0, FALSE) < 0) {
    }
}

typedef struct SndAlarm {
    void *handler;                 /* 0x00 */
    void *arg;                     /* 0x04 */
    u8 id;                         /* 0x08 tells a new alarm from a late old one */
} SndAlarm;
extern SndAlarm gSndAlarms[];

void SNDi_IncAlarmId(int alarm) {
    SndAlarm *record = &gSndAlarms[alarm];

    record->id++;
}

/* Filled by the ARM7. */
typedef struct SndSharedWork {
    u32 finishedCommandTag;        /* 0x00 */
    u32 playerStatus;              /* 0x04 bit per sequence player */
} SndSharedWork;
extern SndSharedWork *gSndSharedWork;

/* Which sequence players play. */
u32 SND_GetPlayerStatus(void) {
    DC_InvalidateRange(&gSndSharedWork->playerStatus, 4);
    return gSndSharedWork->playerStatus;
}

/* Tag of the last command list the ARM7 has finished. */
u32 SNDi_GetFinishedCommandTag(void) {
    DC_InvalidateRange(gSndSharedWork, 4);
    return gSndSharedWork->finishedCommandTag;
}

typedef struct SndWaveArc {
    u8 unused00[0x38];
    u32 waveCount;                 /* 0x38 */
} SndWaveArc;

u32 SND_GetWaveDataCount(SndWaveArc *waveArc) {
    return waveArc->waveCount;
}
