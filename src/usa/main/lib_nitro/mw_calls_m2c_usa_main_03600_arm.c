/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseRefAndNotify main_0208ef38_usa_m2c
#define StartSoundStreamThread main_0208eff8_usa_m2c
#define sndarc_stream_ForceStopStrm main_0208ee3c_usa_m2c
#define SoundFrameUpdate main_0208f04c_usa_m2c
#define IncrementCounterClamped main_0208f650_usa_m2c
#define IsCounterAtLimit main_0208f668_usa_m2c
#define OS_LockMutex target_02093be4
#define OS_UnlockMutex target_02093c68
#define sndarc_stream_ForceStopStrm_bss_021d3fa8 target_021d3fa8
#define StopSoundIfActive target_0208caf4
#define NNS_SndStrmStop target_0208cb70
#define NNS_SndCaptureStartEffect target_0208cc9c
#define SoundUpdateIfActive target_0208cd48
#define sndarc_stream_ShutdownPlayer target_0208eed4
#define NNS_SndCaptureChangeOutputEffect target_0208f074
#define SendSoundCommand16 target_0209628c
#define EffectCallback target_0208f170
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 StopSoundIfActive();
 NNS_SndStrmStop();
 NNS_SndCaptureStartEffect();
 SoundUpdateIfActive();
 sndarc_stream_ShutdownPlayer();
 NNS_SndCaptureChangeOutputEffect();
 OS_LockMutex();
 OS_UnlockMutex();
 SendSoundCommand16();
extern M2C_UNK target_021d3930;
extern M2C_UNK sndarc_stream_ForceStopStrm_bss_021d3fa8;
extern u32 target_020c7bd0;
void EffectCallback();

void ReleaseRefAndNotify(void *arg0) {
    s32 temp_r1;
    s32 temp_r1_2;

    temp_r1 = M2C_FIELD(arg0, s32 *, 0x120);
    if (temp_r1 == 0) {
        return;
    }
    temp_r1_2 = temp_r1 - 1;
    M2C_FIELD(arg0, s32 *, 0x120) = temp_r1_2;
    if (temp_r1_2 != 0) {
        return;
    }
    StopSoundIfActive();
}

void StartSoundStreamThread(M2C_UNK arg0, M2C_UNK arg1, u32 arg2) {
    NNS_SndCaptureChangeOutputEffect(arg2);
    NNS_SndCaptureStartEffect(arg0, arg1, 0, 0x7D00, 2, EffectCallback, &target_020c7bd0);
}

void sndarc_stream_ForceStopStrm(M2C_UNK *arg0) {
    OS_LockMutex(&sndarc_stream_ForceStopStrm_bss_021d3fa8);
    if (M2C_FIELD(&target_021d3930, s32 *, 4) != 0) {
        OS_LockMutex(M2C_FIELD(&target_021d3930, s32 *, 4) + 0x4C8);
    }
    if (((s32) (M2C_FIELD(arg0, s32 *, 0x110) << 0x1E) >> 0x1F) != 0) {
        NNS_SndStrmStop(arg0);
    }
    if (((s32) (M2C_FIELD(arg0, s32 *, 0x110) << 0x1F) >> 0x1F) != 0) {
        M2C_FIELD(arg0, M2C_UNK (**)(M2C_UNK *), 0x170)(arg0);
    }
    sndarc_stream_ShutdownPlayer(arg0);
    OS_UnlockMutex(&sndarc_stream_ForceStopStrm_bss_021d3fa8);
    if (M2C_FIELD(&target_021d3930, s32 *, 4) == 0) {
        return;
    }
    OS_UnlockMutex(M2C_FIELD(&target_021d3930, s32 *, 4) + 0x4C8);
}

void SoundFrameUpdate(void) {
    if (target_020c7bd0 == 1) {
        SendSoundCommand16(0);
    }
    SoundUpdateIfActive();
}

void IncrementCounterClamped(void *arg0) {
    s32 temp_r2;

    temp_r2 = M2C_FIELD(arg0, s32 *, 8);
    if (temp_r2 < (s32) M2C_FIELD(arg0, s32 *, 0xC)) {
        M2C_FIELD(arg0, s32 *, 8) = (s32) (temp_r2 + 1);
    }
}

s32 IsCounterAtLimit(void *arg0) {
    if ((s32) M2C_FIELD(arg0, s32 *, 8) >= (s32) M2C_FIELD(arg0, s32 *, 0xC)) {
        return 1;
    }
    return 0;
}

