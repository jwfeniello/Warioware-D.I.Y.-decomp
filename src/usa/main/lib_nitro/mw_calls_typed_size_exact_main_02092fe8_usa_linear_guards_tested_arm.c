/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OS_InitThread main_02092fe8_usa_linear_guards
#define gOSThreadWork target_021d465c
#define OS_CreateThread target_02093140
#define OS_SetSwitchThreadCallback target_02093778
#define OSi_IdleThreadProc target_020937a0
#define gOSArenaWork target_021d48d8
/* NAMES END */
#pragma optimize_for_size off
#include "wwdiy/nitro_libs.h"

/* gOSThreadWork */
typedef struct OSThreadWork {
    u8 unused00[8];
    OSThread **current;            /* 0x08 */
    BOOL initialized;              /* 0x0C */
    u8 unused10[0x24 - 0x10];
    OSThreadInfo info;             /* 0x24 OSi_ThreadInfo */
    OSThread idle;                 /* 0x34 runs when no other thread can */
    OSThread launcher;             /* 0xF4 the thread of main() */
} OSThreadWork;
NITRO_FIELD(OSThreadWork, launcher, 0xF4);

extern void OS_CreateThread(OSThread *thread, void (*function)(void *), void *arg, void *stack, u32 stackSize,
                            u32 priority);
extern void OS_SetSwitchThreadCallback(void *callback);
extern void OSi_IdleThreadProc(void *arg);
extern OSThreadWork gOSThreadWork;
extern u8 gOSArenaWork[];          /* the idle thread's stack ends here */

extern unsigned long gLinkerSystemStackSize[];
extern unsigned long gLinkerIrqStackSize[];
extern u8 gLinkerDtcm[];
extern u8 gLinkerDtcmDataEnd[];

#define SYS_STACKSIZE ((s32)gLinkerSystemStackSize)
#define IRQ_STACKSIZE ((s32)gLinkerIrqStackSize)
#define STACK_BOTTOM ((u32)gLinkerDtcm + 0x3F80 - IRQ_STACKSIZE)
/* A size of 0 or less means: everything but that many bytes. */
#define STACK_TOP ((SYS_STACKSIZE <= 0) ? ((void *)((u32)gLinkerDtcmDataEnd - SYS_STACKSIZE)) : ((void *)(STACK_BOTTOM - SYS_STACKSIZE)))

#define STACK_MARK_BOTTOM 0xFDDB597D
#define STACK_MARK_TOP 0x7BF9DD5B
#define SHARED_THREAD_INFO (*(OSThreadInfo **)0x027FFFA0)

/* Starts the thread system: what runs now becomes a thread of priority 16 on
 * the system stack, and the idle thread is made. */
void OS_InitThread(void) {
    void *stackTop;

    if (gOSThreadWork.initialized) {
        return;
    }
    gOSThreadWork.initialized = TRUE;
    gOSThreadWork.current = &gOSThreadWork.info.current;
    gOSThreadWork.launcher.priority = 16;
    gOSThreadWork.launcher.id = 0;
    gOSThreadWork.launcher.state = OS_THREAD_STATE_READY;
    gOSThreadWork.launcher.next = NULL;
    gOSThreadWork.launcher.profiler = NULL;
    gOSThreadWork.info.list = &gOSThreadWork.launcher;
    gOSThreadWork.info.current = &gOSThreadWork.launcher;
    stackTop = STACK_TOP;
    gOSThreadWork.launcher.stackBottom = STACK_BOTTOM;
    gOSThreadWork.launcher.stackTop = (u32)stackTop;

    gOSThreadWork.launcher.stackWarningOffset = 0;
    *(u32 *)(STACK_BOTTOM - sizeof(u32)) = STACK_MARK_BOTTOM;

    *(u32 *)gOSThreadWork.launcher.stackTop = STACK_MARK_TOP;
    gOSThreadWork.launcher.joinQueue.tail = NULL;
    gOSThreadWork.launcher.joinQueue.head = NULL;
    gOSThreadWork.info.isNeedRescheduling = FALSE;
    gOSThreadWork.info.irqDepth = 0;
    SHARED_THREAD_INFO = &gOSThreadWork.info;
    OS_SetSwitchThreadCallback(NULL);
    OS_CreateThread(&gOSThreadWork.idle, OSi_IdleThreadProc, NULL, gOSArenaWork, 200, 31);
    gOSThreadWork.idle.priority = 32;
    gOSThreadWork.idle.state = OS_THREAD_STATE_READY;
}
