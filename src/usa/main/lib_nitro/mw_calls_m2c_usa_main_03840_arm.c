/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitOsSubsystems main_02093ea0_usa_m2c
#define SetupMemoryProtectionRegions main_02093fec_usa_m2c
#define ClearDtcmPair target_02092634
#define WriteDtcmMagicValues target_020928a8
#define OS_InitLock target_020928dc
#define OS_InitThread target_02092fe8
#define WaitForDmaIdleWithIrqDisabled target_02093e80
#define OS_InitArena target_02093ee8
#define OS_SetArenaHi target_0209420c
#define OS_SetArenaLo target_02094220
#define CP15_SetProtectionRegion1 target_02094324
#define CP15_SetProtectionRegion2 target_0209432c
#define OSi_InstallExceptionVector target_02094334
#define OS_InitVAlarm target_02094b10
#define OS_InitReset target_02094c04
#define OSi_InitVramExclusive target_02094d34
#define InitSubsystemDefaults target_02095e8c
#define TailCall_02097064 target_02097058
#define InitOsTimerSubsystem target_0209b6b0
#define CARD_Init target_0209db14
#define CTRDG_Init target_020a5c94
#define OS_GetInitArenaHi target_02094080
#define SetCardCommandWord target_0209393c
#define OS_GetInitArenaLo target_02094164
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 ClearDtcmPair();
 WriteDtcmMagicValues();
 OS_InitLock();
 OS_InitThread();
 WaitForDmaIdleWithIrqDisabled();
 OS_InitArena();
 target_02093fec();
 OS_SetArenaHi();
 OS_SetArenaLo();
 CP15_SetProtectionRegion1();
 CP15_SetProtectionRegion2();
 OSi_InstallExceptionVector();
 OS_InitVAlarm();
 OS_InitReset();
 OSi_InitVramExclusive();
 InitSubsystemDefaults();
 TailCall_02097064();
 InitOsTimerSubsystem();
 CARD_Init();
 CTRDG_Init();
M2C_UNK * OS_GetInitArenaHi();
extern s32 SetCardCommandWord();
extern s32 target_021d48d8;
s32 OS_GetInitArenaLo();

void InitOsSubsystems(void) {
    OS_InitArena();
    TailCall_02097064();
    OS_InitLock();
    target_02093fec();
    ClearDtcmPair();
    WriteDtcmMagicValues();
    OSi_InstallExceptionVector();
    InitSubsystemDefaults();
    OS_InitVAlarm();
    OSi_InitVramExclusive();
    OS_InitThread();
    OS_InitReset();
    CTRDG_Init();
    CARD_Init();
    InitOsTimerSubsystem();
    WaitForDmaIdleWithIrqDisabled();
}

void SetupMemoryProtectionRegions(void) {
    OS_SetArenaHi(2, OS_GetInitArenaHi(2U));
    OS_SetArenaLo(2, OS_GetInitArenaLo(2U));
    if ((M2C_FIELD(&target_021d48d8, s32 *, 4) != 0) && (((s32) SetCardCommandWord() & 3) != 1)) {
        return;
    }
    CP15_SetProtectionRegion1(0x0200002B);
    CP15_SetProtectionRegion2(0x023E0021);
}

