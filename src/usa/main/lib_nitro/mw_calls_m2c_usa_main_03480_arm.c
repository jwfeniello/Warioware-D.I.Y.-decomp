/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearLockBit main_0208c110_usa_m2c
#define StopSoundChannels main_0208c058_usa_m2c
#define NNS_SndPlayerPause main_0208c2dc_usa_m2c
#define ClearSoundFlags main_0208c0ac_usa_m2c
#define LockSoundChannels main_0208c010_usa_m2c
#define NNS_SndSetMasterVolume main_0208bf6c_usa_m2c
#define NNS_SndPlayerStopSeq main_0208c230_usa_m2c
#define ShutdownSoundSystem main_0208beb4_usa_m2c
#define TailCall_0208d2d0 main_0208c004_usa_m2c
#define TryAcquireLockBit main_0208c088_usa_m2c
#define ShutdownSoundSystem_bss_021d0540 target_021d0540
#define ClearSoundGlobals target_0208c130
#define NNSi_SndPlayerInit target_0208c460
#define NNSi_SndPlayerStopSeq target_0208c76c
#define NNSi_SndPlayerPause target_0208c7b8
#define ResetSoundGlobals target_0208cd74
#define NNSi_SndCaptureEndSleep target_0208d2d0
#define SendSoundCommand1A target_020960e0
#define SendSoundCommand1B target_02096100
#define SendSoundCommand17 target_020961f4
#define InitSoundSystemOnce target_020962f0
#define FreeToHeapA0B70_0209c3c0 target_0209c3c0
#define PM_AppendPostSleepCallback target_0209c3d8
#define ShutdownSoundSystem_bss_021d0550 target_021d0550
#define ShutdownSoundSystem_bss_021d055c target_021d055c
#define StopAllSoundsAndReset target_0208bfcc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 ClearSoundGlobals();
 NNSi_SndPlayerInit();
 NNSi_SndPlayerStopSeq();
 NNSi_SndPlayerPause();
 ResetSoundGlobals();
 NNSi_SndCaptureEndSleep();
 SendSoundCommand1A();
 SendSoundCommand1B();
 SendSoundCommand17();
 InitSoundSystemOnce();
 FreeToHeapA0B70_0209c3c0();
 PM_AppendPostSleepCallback();
extern M2C_UNK ShutdownSoundSystem_bss_021d0540;
extern M2C_UNK ShutdownSoundSystem_bss_021d0550;
extern M2C_UNK ShutdownSoundSystem_bss_021d055c;
extern s32 target_021d2940;
void StopAllSoundsAndReset();
void target_0208c004();

void ClearLockBit(s32 arg0) {
    M2C_FIELD(&target_021d2940, s32 *, 4) = (s32) (M2C_FIELD(&target_021d2940, s32 *, 4) & ~(1 << arg0));
}

void StopSoundChannels(s32 arg0) {
    if (arg0 == 0) {
        return;
    }
    SendSoundCommand1B(arg0, 0);
    M2C_FIELD(&target_021d2940, s32 *, 8) = (s32) (M2C_FIELD(&target_021d2940, s32 *, 8) & ~arg0);
}

void NNS_SndPlayerPause(s32 *arg0) {
    NNSi_SndPlayerPause(*arg0);
}

void ClearSoundFlags(s32 arg0) {
    target_021d2940 &= ~arg0;
}

s32 LockSoundChannels(s32 arg0) {
    if (arg0 == 0) {
        return 1;
    }
    if (arg0 & M2C_FIELD(&target_021d2940, s32 *, 8)) {
        return 0;
    }
    SendSoundCommand1A(arg0, 0);
    M2C_FIELD(&target_021d2940, s32 *, 8) = (s32) (M2C_FIELD(&target_021d2940, s32 *, 8) | arg0);
    return 1;
}

void NNS_SndSetMasterVolume(void) {
    SendSoundCommand17();
}

void NNS_SndPlayerStopSeq(M2C_UNK **arg0) {
    NNSi_SndPlayerStopSeq(*arg0);
}

void ShutdownSoundSystem(void) {
    if (M2C_FIELD(&ShutdownSoundSystem_bss_021d0540, s32 *, 0xC) != 0) {
        return;
    }
    M2C_FIELD(&ShutdownSoundSystem_bss_021d0540, s32 *, 0xC) = 1;
    InitSoundSystemOnce();
    M2C_FIELD(&ShutdownSoundSystem_bss_021d0540, void (**)(), 0x10) = StopAllSoundsAndReset;
    M2C_FIELD(&ShutdownSoundSystem_bss_021d0540, s32 *, 0x14) = 0;
    M2C_FIELD(&ShutdownSoundSystem_bss_021d0540, void (**)(), 0x1C) = target_0208c004;
    M2C_FIELD(&ShutdownSoundSystem_bss_021d0540, s32 *, 0x20) = 0;
    FreeToHeapA0B70_0209c3c0(&ShutdownSoundSystem_bss_021d0550);
    PM_AppendPostSleepCallback(&ShutdownSoundSystem_bss_021d055c);
    ClearSoundGlobals();
    ResetSoundGlobals();
    NNSi_SndPlayerInit();
    M2C_FIELD(&ShutdownSoundSystem_bss_021d0540, s8 *, 0) = -1;
    M2C_FIELD(&ShutdownSoundSystem_bss_021d0540, s32 *, 4) = 1;
}

void TailCall_0208d2d0(void) {
    NNSi_SndCaptureEndSleep();
}

s32 TryAcquireLockBit(s32 arg0) {
    if (arg0 & target_021d2940) {
        return 0;
    }
    target_021d2940 |= arg0;
    return 1;
}

