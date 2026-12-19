/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define G2S_GetBG0ScrPtr main_02090f70_usa_body
#define G2S_GetBG1ScrPtr main_02090fc4_usa_body
#define G2S_GetBG0CharPtr main_02091208_usa_body
#define G2S_GetBG1CharPtr main_0209125c_usa_body
#define G2x_SetBlendAlpha_ main_020913d4_usa_body
#define OS_IrqDummy main_02092528_usa_call
#define OS_SetIrqMask main_020927f0_usa_body
#define OS_EnableIrqMask main_0209281c_usa_body
#define OS_DisableIrqMask main_0209284c_usa_body
#define OS_ResetRequestIrqMask main_0209287c_usa_body
#define OSi_AllocateCartridgeBus main_02092b50_usa_body
#define OSi_FreeCartridgeBus main_02092b68_usa_body
#define OSi_AllocateCardBus main_02092bd4_usa_body
#define OSi_FreeCardBus main_02092bec_usa_body
#define OS_ReadOwnerOfLockWord main_02092c04_usa_call
#define OSi_RemoveLinkFromQueue main_02092dc0_usa_body
#define OSi_RemoveMutexLinkFromQueue main_02092e48_usa_body
#define OS_IsThreadAvailable main_02093130_usa
#define OSi_CancelThreadAlarmForSleep main_020933c8_usa_call
#define OS_JoinThread main_020933e0_usa_call
#define OS_WakeupThreadDirect main_020934dc_usa_call
#define OS_RescheduleThread main_0209352c_usa_call
#define OS_GetThreadPriority main_020936a8_usa
#define OS_SetThreadDestructor main_02093818_usa
#define OS_DisableInterrupts target_02094b6c
#define OS_RestoreInterrupts target_02094b80
#define OSi_RescheduleThread target_02092f20
#define OS_SleepThread target_02093424
#define OS_CancelAlarm target_02094988
#define gOSThreadInitialized target_021d4668
/* NAMES END */
#include "wwdiy/nitro_libs.h"

extern void OSi_RescheduleThread(void);
extern void OS_SleepThread(OSThreadQueue *queue);
extern void OS_CancelAlarm(void *alarm);
extern u32 OS_DisableInterrupts(void);
extern u32 OS_RestoreInterrupts(u32 state);

/* ---- gx ---- */

#define REG_BG0CNT_SUB REG16(0x04001008)
#define REG_BG1CNT_SUB REG16(0x0400100A)
#define VRAM_SUB_BG 0x06200000
#define BGCNT_SCREEN_BASE 0x1F00   /* tilemap, in steps of 0x800 */
#define BGCNT_CHAR_BASE 0x3C       /* tiles, in steps of 0x4000 */

/* Where the tilemap (Scr) and the tiles (Char) of backgrounds 0 and 1 of the
 * sub screen are. */

u32 G2S_GetBG0ScrPtr(void) {
    return ((REG_BG0CNT_SUB & BGCNT_SCREEN_BASE) >> 8) * 0x800 + VRAM_SUB_BG;
}

u32 G2S_GetBG1ScrPtr(void) {
    return ((REG_BG1CNT_SUB & BGCNT_SCREEN_BASE) >> 8) * 0x800 + VRAM_SUB_BG;
}

u32 G2S_GetBG0CharPtr(void) {
    return ((REG_BG0CNT_SUB & BGCNT_CHAR_BASE) >> 2) * 0x4000 + VRAM_SUB_BG;
}

u32 G2S_GetBG1CharPtr(void) {
    return ((REG_BG1CNT_SUB & BGCNT_CHAR_BASE) >> 2) * 0x4000 + VRAM_SUB_BG;
}

#define BLEND_ALPHA 0x40

/* Lets `firstPlanes` show `secondPlanes` through, by two weights of 0 to 16.
 * Writes BLDCNT and BLDALPHA of one screen at once. */
void G2x_SetBlendAlpha_(volatile u32 *blendRegisters, int firstPlanes, int secondPlanes, int weight1, int weight2) {
    *blendRegisters = firstPlanes | BLEND_ALPHA | (secondPlanes << 8) | ((weight1 | (weight2 << 8)) << 16);
}

/* ---- os: interrupts ---- */

/* For interrupts without a handler. */
void OS_IrqDummy(void) {
}

#define REG_IME REG16(0x04000208)  /* all interrupts on or off */
#define REG_IE REG32(0x04000210)   /* enabled interrupts */
#define REG_IF REG32(0x04000214)   /* requested interrupts */

/* These four change an interrupt register with the interrupts off and return
 * its old value. */

u32 OS_SetIrqMask(u32 interrupts) {
    u16 enabled = REG_IME;
    u32 previous;

    REG_IME = 0;
    previous = REG_IE;
    REG_IE = interrupts;
    (void)REG_IME;
    REG_IME = enabled;
    return previous;
}

u32 OS_EnableIrqMask(u32 interrupts) {
    u16 enabled = REG_IME;
    u32 previous;

    REG_IME = 0;
    previous = REG_IE;
    REG_IE = previous | interrupts;
    (void)REG_IME;
    REG_IME = enabled;
    return previous;
}

u32 OS_DisableIrqMask(u32 interrupts) {
    u16 enabled = REG_IME;
    u32 previous;

    REG_IME = 0;
    previous = REG_IE;
    REG_IE = previous & ~interrupts;
    (void)REG_IME;
    REG_IME = enabled;
    return previous;
}

/* Writing a 1 clears a request. */
u32 OS_ResetRequestIrqMask(u32 interrupts) {
    u16 enabled = REG_IME;
    u32 previous;

    REG_IME = 0;
    previous = REG_IF;
    REG_IF = interrupts;
    (void)REG_IME;
    REG_IME = enabled;
    return previous;
}

/* ---- os: who owns the card slots ---- */

#define REG_EXMEMCNT REG16(0x04000204)
#define EXMEM_CARTRIDGE_ARM7 0x80  /* slot 2 (Game Boy Advance) is the ARM7's */
#define EXMEM_CARD_ARM7 0x800      /* slot 1 (DS card) is the ARM7's */

void OSi_AllocateCartridgeBus(void) {
    REG_EXMEMCNT &= ~EXMEM_CARTRIDGE_ARM7;
}

void OSi_FreeCartridgeBus(void) {
    REG_EXMEMCNT |= EXMEM_CARTRIDGE_ARM7;
}

void OSi_AllocateCardBus(void) {
    REG_EXMEMCNT &= ~EXMEM_CARD_ARM7;
}

void OSi_FreeCardBus(void) {
    REG_EXMEMCNT |= EXMEM_CARD_ARM7;
}

/* A lock shared by the two CPUs. */
typedef struct OSLockWord {
    u32 locked;                    /* 0x00 */
    u16 ownerId;                   /* 0x04 */
} OSLockWord;

u16 OS_ReadOwnerOfLockWord(volatile OSLockWord *lock) {
    return lock->ownerId;
}

/* ---- os: threads ---- */

/* Takes the first thread out of a queue; NULL when it is empty. */
OSThread *OSi_RemoveLinkFromQueue(OSThreadQueue *queue) {
    OSThread *thread = queue->head;
    OSThread *next;

    if (thread != NULL) {
        next = thread->nextInQueue;
        queue->head = next;
        if (next != NULL) {
            next->previousInQueue = NULL;
        } else {
            queue->tail = NULL;
            thread->queue = NULL;
        }
    }
    return thread;
}

/* Takes the first mutex out of a thread's list; NULL when it holds none. */
OSMutex *OSi_RemoveMutexLinkFromQueue(OSMutexQueue *queue) {
    OSMutex *mutex = queue->head;
    OSMutex *next;

    if (mutex != NULL) {
        next = mutex->next;
        queue->head = next;
        if (next != NULL) {
            next->previous = NULL;
        } else {
            queue->tail = NULL;
        }
    }
    return mutex;
}

extern BOOL gOSThreadInitialized;

/* Whether OS_InitThread has run. */
BOOL OS_IsThreadAvailable(void) {
    return gOSThreadInitialized;
}

/* Stops the alarm that would wake a thread from OS_Sleep. */
void OSi_CancelThreadAlarmForSleep(OSThread *thread) {
    void *alarm = thread->sleepAlarm;

    if (alarm != NULL) {
        OS_CancelAlarm(alarm);
    }
}

/* Waits until another thread has ended. */
void OS_JoinThread(OSThread *thread) {
    u32 state = OS_DisableInterrupts();

    if (thread->state != OS_THREAD_STATE_TERMINATED) {
        OS_SleepThread(&thread->joinQueue);
    }
    OS_RestoreInterrupts(state);
}

/* Makes a sleeping thread ready to run. */
void OS_WakeupThreadDirect(OSThread *thread) {
    u32 state = OS_DisableInterrupts();

    thread->state = OS_THREAD_STATE_READY;
    OSi_RescheduleThread();
    OS_RestoreInterrupts(state);
}

/* Switches to the ready thread of the highest priority. */
void OS_RescheduleThread(void) {
    u32 state = OS_DisableInterrupts();

    OSi_RescheduleThread();
    OS_RestoreInterrupts(state);
}

u32 OS_GetThreadPriority(OSThread *thread) {
    return thread->priority;
}

/* Sets the function that runs when the thread ends. */
void OS_SetThreadDestructor(OSThread *thread, void *destructor) {
    thread->destructor = destructor;
}
