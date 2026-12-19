/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NNSi_SndInitResourceMgr main_0208c130_usa
#define OS_InitIrqTable main_02092634_usa
#define MBi_ClearSendStatus main_020a2ee0_usa
#define CTRDGi_CallbackForSetPhi main_020a5fd8_usa
/* NAMES END */
/* This file is built by Clang and checked by its plain bytes, so it keeps
 * literal addresses and includes nothing. None of these functions returns
 * anything in its library; here they do because the address is left in the
 * result register. */

typedef unsigned int u32;
typedef unsigned char u8;

typedef struct SndLockedResources {
    u32 captures;                  /* 0x00 */
    u32 alarms;                    /* 0x04 */
    u32 channels;                  /* 0x08 */
} SndLockedResources;
#define LOCKED ((volatile SndLockedResources *)0x021D2940) /* gSndLockedResources */

/* No sound channel, alarm or capture is taken. */
u32 NNSi_SndInitResourceMgr(void) {
    LOCKED->channels = 0;
    LOCKED->captures = 0;
    LOCKED->alarms = 0;
    return (u32)LOCKED;
}

typedef struct OSThreadQueue {
    u32 head;                      /* 0x00 */
    u32 tail;                      /* 0x04 */
} OSThreadQueue;
#define IRQ_THREAD_QUEUE ((volatile OSThreadQueue *)0x027E0060) /* threads in OS_WaitIrq */

/* Empties the queue of threads that wait for an interrupt. */
u32 OS_InitIrqTable(void) {
    IRQ_THREAD_QUEUE->tail = 0;
    IRQ_THREAD_QUEUE->head = 0;
    return (u32)IRQ_THREAD_QUEUE;
}

#define BEACON_WORK 0x021D7B80     /* gMBBeaconWork */

/* Starts the download-play beacon over with its first part. */
u32 MBi_ClearSendStatus(void) {
    volatile u8 *status = (volatile u8 *)(BEACON_WORK + 0x25);

    status[0] = 0;
    status[1] = 0;
    status[2] = 0;
    status[3] = 0;
    status[4] = 0;
    return BEACON_WORK;
}

#define PHI_WORK ((volatile u32 *)0x021DD680) /* gCtrdgPhiWork */

/* ARM7 answer to CTRDG_SetPhiClock: the request is done. */
u32 CTRDGi_CallbackForSetPhi(void) {
    PHI_WORK[1] = 0;
    return (u32)PHI_WORK;
}
