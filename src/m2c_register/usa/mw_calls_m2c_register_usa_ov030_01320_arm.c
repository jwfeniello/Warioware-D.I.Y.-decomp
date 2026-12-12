/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShutdownSoundSystem target_0208beb4
#define ReleaseHandle_0208c230 target_0208c230
#define ClearWord target_0208c33c
#define NNS_SndPlayerSetVolume target_0208c368
#define NNS_SndPlayerSetTrackPitch target_0208c3b0
#define NNS_SndArcPlayerSetup target_0208e894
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


 ShutdownSoundSystem();
 target_0208c14c();
 target_0208c164();
 target_0208c184();
 ReleaseHandle_0208c230();
 ClearWord();
 NNS_SndPlayerSetVolume();
 NNS_SndPlayerSetTrackPitch();
 target_0208d698();
 NNS_SndArcPlayerSetup();
 target_0208e978();
 target_02244b80();
extern M2C_UNK target_02251748;
extern u8 *target_022557ac;
extern u8 *target_022557b8;
s32 target_0209f354();
s32 target_02241f84();
u8 * target_022438b4();
void target_0223d268();
void target_0223e064();

void ov030_0223d204_usa_m2c_register(M2C_UNK arg0) {
    NNS_SndPlayerSetVolume(target_022557ac + 0x94, arg0);
}

void ov030_0223d224_usa_m2c_register(M2C_UNK arg0, M2C_UNK arg1) {
    NNS_SndPlayerSetTrackPitch(target_022557ac + 0x94, arg0, arg1);
}

void ov030_0223d248_usa_m2c_register(void) {
    ReleaseHandle_0208c230(target_022557ac + 0x94, 0);
}

void ov030_0223d0e4_usa_m2c_register(void) {
    M2C_UNK sp0;
    s32 var_r7;
    s32 var_r6;
    s32 var_r5;
    s32 var_r4;

    target_022557ac = target_022438b4(0xA0, 4);
    M2C_FIELD(target_022557ac, s32 *, 0x98) = target_02241f84(&target_02251748, &sp0, 0x20);
    ShutdownSoundSystem();
    target_0208d698(target_022557ac, M2C_FIELD(target_022557ac, s32 *, 0x98));
    NNS_SndArcPlayerSetup(0);
    ClearWord(target_022557ac + 0x94);
    var_r7 = 0;
    var_r6 = 0x7F;
    var_r5 = 1;
    var_r4 = 0;
    do {
        target_0208c14c(var_r7, 0x7F);
        target_0208c164(var_r7, 1);
        target_0208c184(var_r7, 0);
        var_r7 += 1;
    } while (var_r7 < 0x20);
    M2C_FIELD(target_022557ac, s32 *, 0x9C) = target_02244b80(0, target_0223d268, 0, 0xC8);
}

void ov030_0223d1e0_usa_m2c_register(M2C_UNK arg0) {
    target_0208e978(target_022557ac + 0x94, 0, arg0);
}

s32 ov030_0223df34_usa_m2c_register(void) {
    if (target_0209f354(target_0223e064, target_022557b8 + 0x1374) == 2) {
        return 1;
    }
    return 0;
}

