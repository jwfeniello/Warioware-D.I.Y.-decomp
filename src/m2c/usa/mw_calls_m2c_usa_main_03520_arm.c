/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StopSoundIfActive main_0208caf4_usa_m2c
#define TailCall_0208c9c0 main_0208c710_usa_m2c
#define SoundUpdateIfActive main_0208cd48_usa_m2c
#define StopSoundChannel main_0208c920_usa_m2c
#define StopSoundChannels target_0208c058
#define SendSoundCommand01 target_02095ea4
#define SendCommand06 target_02095f44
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


 StopSoundChannels();
 target_0208c9c0();
 target_0208d180();
 SendSoundCommand01();
 SendCommand06();
extern M2C_UNK target_021d32f4;

void StopSoundIfActive(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x44) == 0) {
        return;
    }
    StopSoundChannels();
    M2C_FIELD(arg0, s32 *, 0x44) = 0;
    M2C_FIELD(arg0, s32 *, 0x48) = 0;
}

void TailCall_0208c9c0(void) {
    target_0208c9c0();
}

void SoundUpdateIfActive(void) {
    if (M2C_FIELD(&target_021d32f4, s32 *, 0x48) == 0) {
        return;
    }
    if (M2C_FIELD(&target_021d32f4, s32 *, 0x4C) != 1) {
        return;
    }
    target_0208d180();
}

void StopSoundChannel(M2C_UNK **arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x2C) == 2) {
        SendCommand06(M2C_FIELD(arg0, u8 *, 0x3C), 0xFFFFFD2D);
    }
    SendSoundCommand01(M2C_FIELD(arg0, u8 *, 0x3C));
    target_0208c9c0(arg0);
}

