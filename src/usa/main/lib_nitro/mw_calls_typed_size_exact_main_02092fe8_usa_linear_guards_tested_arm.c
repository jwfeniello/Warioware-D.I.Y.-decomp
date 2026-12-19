/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OS_InitThread main_02092fe8_usa_linear_guards
#define OS_CreateThread target_02093140
#define OS_SetSwitchThreadCallback target_02093778
#define InitThenHaltLoop target_020937a0
/* NAMES END */
#pragma optimize_for_size off
/* NitroSDK OS_InitThread. */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct Thread {
    u8 pad0[0x64];
    u32 state;          /* 0x64 */
    struct Thread *next; /* 0x68 */
    u32 id;             /* 0x6c */
    u32 priority;       /* 0x70 */
    void *profiler;     /* 0x74 */
    u8 pad78[0x90 - 0x78];
    u32 stackTop;       /* 0x90 */
    u32 stackBottom;    /* 0x94 */
    u32 stackWarningOffset; /* 0x98 */
    void *joinHead;     /* 0x9c */
    void *joinTail;     /* 0xa0 */
} Thread;

typedef struct ThreadInfo {
    u16 isNeedRescheduling;
    u16 irqDepth;
    Thread *current;
    Thread *list;
    void *switchCallback;
} ThreadInfo;

typedef struct ThreadData {
    u8 pad0[8];
    Thread **currentPtr;  /* 0x08 */
    s32 initialized;      /* 0x0c */
    u8 pad10[0x24 - 0x10];
    ThreadInfo info;      /* 0x24 */
    Thread idle;          /* 0x34 */
    u8 padd8[0xf4 - 0xd8];
    Thread launcher;      /* 0xf4 */
} ThreadData;

extern u32 OS_CreateThread(Thread *, void (*)(void *), void *, void *, u32, u32);
extern u32 OS_SetSwitchThreadCallback(void *);
extern void InitThenHaltLoop(void *);
extern ThreadData target_021d465c;
extern u8 target_021d48d8[];
extern unsigned long target_00000000[]; /* SDK_SYS_STACKSIZE */
extern unsigned long target_00000800[]; /* SDK_IRQ_STACKSIZE */
extern u8 target_027e0000[]; /* HW_DTCM */
extern u8 target_027e0080[]; /* arena DTCM start */

#define SYS_STACKSIZE ((s32)target_00000000)
#define IRQ_STACKSIZE ((s32)target_00000800)
#define STACK_HI_MAX ((u32)target_027e0000 + 0x3f80 - IRQ_STACKSIZE)
#define STACK_TOP ((SYS_STACKSIZE <= 0) ? ((void *)((u32)target_027e0080 - SYS_STACKSIZE)) : ((void *)(STACK_HI_MAX - SYS_STACKSIZE)))

void OS_InitThread(void) {
    void *stackTop;
    if (target_021d465c.initialized) {
        return;
    }
    target_021d465c.initialized = 1;
    target_021d465c.currentPtr = &target_021d465c.info.current;
    target_021d465c.launcher.priority = 0x10;
    target_021d465c.launcher.id = 0;
    target_021d465c.launcher.state = 1;
    target_021d465c.launcher.next = 0;
    target_021d465c.launcher.profiler = 0;
    target_021d465c.info.list = &target_021d465c.launcher;
    target_021d465c.info.current = &target_021d465c.launcher;
    stackTop = STACK_TOP;
    target_021d465c.launcher.stackBottom = STACK_HI_MAX;
    target_021d465c.launcher.stackTop = (u32)stackTop;

    target_021d465c.launcher.stackWarningOffset = 0;
    *(u32 *)(STACK_HI_MAX - sizeof(u32)) = 0xfddb597du;

    *(u32 *)target_021d465c.launcher.stackTop = 0x7bf9dd5bu;
    target_021d465c.launcher.joinTail = 0;
    target_021d465c.launcher.joinHead = 0;
    target_021d465c.info.isNeedRescheduling = 0;
    target_021d465c.info.irqDepth = 0;
    *(ThreadInfo **)0x27fffa0u = &target_021d465c.info;
    OS_SetSwitchThreadCallback(0);
    OS_CreateThread(&target_021d465c.idle, InitThenHaltLoop, 0, target_021d48d8, 0xc8u, 0x1fu);
    target_021d465c.idle.priority = 0x20u;
    target_021d465c.idle.state = 1;
}
