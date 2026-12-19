/* WCM: start and end of the library. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WCM_Finish main_02084c08_usa_context
#define WCM_Init main_02084af0_usa_context
#define gWcmWork target_021cf50c
#define OS_RestoreInterrupts target_02094b80
#define OS_DisableInterrupts target_02094b6c
#define WcmInitOption target_02085a54
#define WCMi_InitCpsif target_020870dc
#define OS_InitTick target_02094564
#define OS_InitAlarm target_02094790
#define OS_CreateAlarm target_020947e0
#define OS_IsTickAvailable target_020945dc
#define OS_IsAlarmAvailable target_020947d0
/* NAMES END */
#include "wwdiy/net_stack.h"

int WcmInitOption();
int WCMi_InitCpsif();
int OS_InitTick();
int OS_InitAlarm();
int OS_CreateAlarm();
int OS_RestoreInterrupts();
extern int OS_IsTickAvailable();
extern int OS_IsAlarmAvailable();
extern int OS_DisableInterrupts();
extern WcmWork *gWcmWork;

/* Forgets the work area; fails unless the library is idle. */
int WCM_Finish(void) {
    int irq;

    irq = OS_DisableInterrupts();
    if (gWcmWork == 0) {
        OS_RestoreInterrupts(irq);
        return WCM_RESULT_FAILED;
    }
    if (gWcmWork->phase != WCM_PHASE_WAITING) {
        OS_RestoreInterrupts(irq);
        return WCM_RESULT_FAILED;
    }
    gWcmWork = 0;
    OS_RestoreInterrupts(irq);
    return WCM_RESULT_OK;
}

/* Takes a work area of 0x2300 bytes, aligned to 32, and sets it up. Starts
 * the OS tick and alarms if the game has not. */
int WCM_Init(WcmWork *work, u32 size) {
    int irq;

    irq = OS_DisableInterrupts();
    if (gWcmWork != 0) {
        OS_RestoreInterrupts(irq);
        return WCM_RESULT_FAILED;
    }
    if (work == 0) {
        OS_RestoreInterrupts(irq);
        return WCM_RESULT_FAILED;
    }
    if ((u32)work & 0x1F) {
        OS_RestoreInterrupts(irq);
        return WCM_RESULT_FAILED;
    }
    if (size < WCM_WORK_SIZE) {
        OS_RestoreInterrupts(irq);
        return WCM_RESULT_NO_MEMORY;
    }
    gWcmWork = work;
    work->phase = WCM_PHASE_WAITING;
    gWcmWork->notifyId = 0;
    gWcmWork->maxScanTime = 0;
    gWcmWork->apListLock = 0;
    gWcmWork->resetting = 0;
    gWcmWork->authId = 0;
    gWcmWork->connectFailStatus = 0;
    WcmInitOption();
    WCMi_InitCpsif();
    if (OS_IsTickAvailable() == 0) {
        OS_InitTick();
    }
    if (OS_IsAlarmAvailable() == 0) {
        OS_InitAlarm();
    }
    OS_CreateAlarm(gWcmWork->keepAliveAlarm);
    OS_RestoreInterrupts(irq);
    return WCM_RESULT_OK;
}
