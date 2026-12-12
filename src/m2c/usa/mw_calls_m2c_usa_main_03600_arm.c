/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseRefAndNotify main_0208ef38_usa_m2c
#define StartSoundStreamThread main_0208eff8_usa_m2c
#define StopSoundChannel_0208ee3c main_0208ee3c_usa_m2c
#define SoundFrameUpdate main_0208f04c_usa_m2c
#define IncrementCounterClamped main_0208f650_usa_m2c
#define IsCounterAtLimit main_0208f668_usa_m2c
#define OS_LockMutex target_02093be4
#define OS_UnlockMutex target_02093c68
#define StopSoundIfActive target_0208caf4
#define StopIfActive target_0208cb70
#define SoundUpdateIfActive target_0208cd48
#define NNS_SndCaptureChangeOutputEffect target_0208f074
#define SendSoundCommand16 target_0209628c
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


 StopSoundIfActive();
 StopIfActive();
 target_0208cc9c();
 SoundUpdateIfActive();
 target_0208eed4();
 NNS_SndCaptureChangeOutputEffect();
 OS_LockMutex();
 OS_UnlockMutex();
 SendSoundCommand16();
extern M2C_UNK target_021d3930;
extern M2C_UNK target_021d3fa8;
extern u32 target_020c7bd0;
void target_0208f170();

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
    target_0208cc9c(arg0, arg1, 0, 0x7D00, 2, target_0208f170, &target_020c7bd0);
}

void StopSoundChannel_0208ee3c(M2C_UNK *arg0) {
    OS_LockMutex(&target_021d3fa8);
    if (M2C_FIELD(&target_021d3930, s32 *, 4) != 0) {
        OS_LockMutex(M2C_FIELD(&target_021d3930, s32 *, 4) + 0x4C8);
    }
    if (((s32) (M2C_FIELD(arg0, s32 *, 0x110) << 0x1E) >> 0x1F) != 0) {
        StopIfActive(arg0);
    }
    if (((s32) (M2C_FIELD(arg0, s32 *, 0x110) << 0x1F) >> 0x1F) != 0) {
        M2C_FIELD(arg0, M2C_UNK (**)(M2C_UNK *), 0x170)(arg0);
    }
    target_0208eed4(arg0);
    OS_UnlockMutex(&target_021d3fa8);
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

