/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitOsSubsystems main_02093ea0_usa_m2c
#define SetupMemoryProtectionRegions main_02093fec_usa_m2c
#define ClearDtcmPair target_02092634
#define WriteDtcmMagicValues target_020928a8
#define InitOsThreadSystem target_02092fe8
#define WaitForDmaIdleWithIrqDisabled target_02093e80
#define OS_InitArena target_02093ee8
#define OS_SetArenaHi target_0209420c
#define OS_SetArenaLo target_02094220
#define CP15_SetProtectionRegion1 target_02094324
#define CP15_SetProtectionRegion2 target_0209432c
#define InitSubsystemDefaults target_02095e8c
#define TailCall_02097064 target_02097058
#define InitOsTimerSubsystem target_0209b6b0
#define SetupMemoryRegionCommand target_02094080
#define SetCardCommandWord target_0209393c
#define SetCardCommandRegisters target_02094164
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))


 ClearDtcmPair();
 WriteDtcmMagicValues();
 target_020928dc();
 InitOsThreadSystem();
 WaitForDmaIdleWithIrqDisabled();
 OS_InitArena();
 target_02093fec();
 OS_SetArenaHi();
 OS_SetArenaLo();
 CP15_SetProtectionRegion1();
 CP15_SetProtectionRegion2();
 target_02094334();
 target_02094b10();
 target_02094c04();
 target_02094d34();
 InitSubsystemDefaults();
 TailCall_02097064();
 InitOsTimerSubsystem();
 target_0209db14();
 target_020a5c94();
M2C_UNK * SetupMemoryRegionCommand();
extern s32 SetCardCommandWord();
extern s32 target_021d48d8;
s32 SetCardCommandRegisters();

void InitOsSubsystems(void) {
    OS_InitArena();
    TailCall_02097064();
    target_020928dc();
    target_02093fec();
    ClearDtcmPair();
    WriteDtcmMagicValues();
    target_02094334();
    InitSubsystemDefaults();
    target_02094b10();
    target_02094d34();
    InitOsThreadSystem();
    target_02094c04();
    target_020a5c94();
    target_0209db14();
    InitOsTimerSubsystem();
    WaitForDmaIdleWithIrqDisabled();
}

void SetupMemoryProtectionRegions(void) {
    OS_SetArenaHi(2, SetupMemoryRegionCommand(2U));
    OS_SetArenaLo(2, SetCardCommandRegisters(2U));
    if ((M2C_FIELD(&target_021d48d8, s32 *, 4) != 0) && (((s32) SetCardCommandWord() & 3) != 1)) {
        return;
    }
    CP15_SetProtectionRegion1(0x0200002B);
    CP15_SetProtectionRegion2(0x023E0021);
}

