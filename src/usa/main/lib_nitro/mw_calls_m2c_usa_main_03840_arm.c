/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OS_Init main_02093ea0_usa_m2c
#define OS_InitArenaEx main_02093fec_usa_m2c
#define OS_InitIrqTable target_02092634
#define OS_SetIrqStackChecker target_020928a8
#define OS_InitLock target_020928dc
#define OS_InitThread target_02092fe8
#define OSi_WaitVCount0 target_02093e80
#define OS_InitArena target_02093ee8
#define OS_SetArenaHi target_0209420c
#define OS_SetArenaLo target_02094220
#define OS_GetInitArenaHi target_02094080
#define OS_GetInitArenaLo target_02094164
#define OS_GetConsoleType target_0209393c
#define OS_SetProtectionRegion1 target_02094324
#define OS_SetProtectionRegion2 target_0209432c
#define OSi_InstallExceptionVector target_02094334
#define OS_InitVAlarm target_02094b10
#define OS_InitReset target_02094c04
#define OSi_InitVramExclusive target_02094d34
#define MI_Init target_02095e8c
#define PXI_Init target_02097058
#define PM_Init target_0209b6b0
#define CARD_Init target_0209db14
#define CTRDG_Init target_020a5c94
#define gOSArenaWork target_021d48d8
/* NAMES END */
#include "wwdiy/nitro_libs.h"

/* The build links calls inside this file by address, so they need a name of
 * their own. */
#define OS_InitArenaEx_call target_02093fec

extern void OS_InitIrqTable(void);
extern void OS_SetIrqStackChecker(void);
extern void OS_InitLock(void);
extern void OS_InitThread(void);
extern void OSi_WaitVCount0(void);
extern void OS_InitArena(void);
extern void OS_SetArenaHi(int arena, u32 address);
extern void OS_SetArenaLo(int arena, u32 address);
extern u32 OS_GetInitArenaHi(int arena);
extern u32 OS_GetInitArenaLo(int arena);
extern s32 OS_GetConsoleType(void);
extern void OS_SetProtectionRegion1(u32 region);
extern void OS_SetProtectionRegion2(u32 region);
extern void OSi_InstallExceptionVector(void);
extern void OS_InitVAlarm(void);
extern void OS_InitReset(void);
extern void OSi_InitVramExclusive(void);
extern void MI_Init(void);
extern void PXI_Init(void);
extern void PM_Init(void);
extern void CARD_Init(void);
extern void CTRDG_Init(void);
void OS_InitArenaEx_call(void);

/* Starts the parts of the operating system. */
void OS_Init(void) {
    OS_InitArena();
    PXI_Init();
    OS_InitLock();
    OS_InitArenaEx_call();
    OS_InitIrqTable();
    OS_SetIrqStackChecker();
    OSi_InstallExceptionVector();
    MI_Init();
    OS_InitVAlarm();
    OSi_InitVramExclusive();
    OS_InitThread();
    OS_InitReset();
    CTRDG_Init();
    CARD_Init();
    PM_Init();
    OSi_WaitVCount0();
}

#define ARENA_MAIN_EXTENDED 2
extern OSArenaWork gOSArenaWork;

/* Sets up the arena of the extended main memory that only development systems
 * have. Without it the protection regions are set for a retail DS. */
void OS_InitArenaEx(void) {
    OS_SetArenaHi(ARENA_MAIN_EXTENDED, OS_GetInitArenaHi(ARENA_MAIN_EXTENDED));
    OS_SetArenaLo(ARENA_MAIN_EXTENDED, OS_GetInitArenaLo(ARENA_MAIN_EXTENDED));
    if (gOSArenaWork.useExtendedMemory && (OS_GetConsoleType() & 3) != 1) {
        return;
    }
    OS_SetProtectionRegion1(0x0200002B); /* 0x02000000, 4 MB */
    OS_SetProtectionRegion2(0x023E0021); /* 0x023E0000, 128 KB */
}
