/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DisableDisplayCaptureMode main_0208fd44_usa_m2c
#define DisableSubObjExtPalette main_02090c80_usa_m2c
#define GX_ResetBankForBGExtPltt main_02090c24_usa_m2c
#define TakeAndProcessPendingFlags main_02090bf0_usa_m2c
#define DisableMainExtPalette main_02090c48_usa_m2c
#define EncodeSignedBrightness main_0208fe4c_usa_m2c
#define Call_02090bf0_021d45a8 main_02090c6c_usa_m2c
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


 target_0208fed4();
 target_02090bf0();
extern u16 target_020c7ca8;
extern u16 target_021d459c;
extern u16 target_021d45a0;
extern u16 target_021d45a8;
extern u16 target_021d45ae;
extern u16 target_021d45b0;
extern u16 target_021d45b6;

void DisableDisplayCaptureMode(void) {
    s32 temp_ip;

    temp_ip = *(s32 *)0x04000000;
    target_020c7ca8 = 0;
    target_021d459c = (u16) ((u32) (temp_ip & 0x30000) >> 0x10);
    *(s32 *)0x04000000 = temp_ip & ~0x30000;
}

void DisableSubObjExtPalette(void) {
    *(s32 *)0x04001000 &= ~0x40000000;
    target_02090bf0(&target_021d45b6);
}

void GX_ResetBankForBGExtPltt(void) {
    *(s32 *)0x04000000 &= ~0x40000000;
    target_02090bf0(&target_021d45ae);
}

u16 TakeAndProcessPendingFlags(u16 *arg0) {
    u16 temp_r4;

    temp_r4 = *arg0;
    *arg0 = 0;
    target_021d45a0 |= temp_r4;
    target_0208fed4(temp_r4);
    return temp_r4;
}

void DisableMainExtPalette(void) {
    *(s32 *)0x04000000 &= ~0x80000000;
    target_02090bf0(&target_021d45b0);
}

void EncodeSignedBrightness(s16 *arg0, s32 arg1) {
    if (arg1 == 0) {
        *arg0 = 0;
        return;
    }
    if (arg1 > 0) {
        *arg0 = arg1 | 0x4000;
        return;
    }
    *arg0 = (0 - arg1) | 0x8000;
}

void Call_02090bf0_021d45a8(void) {
    target_02090bf0(&target_021d45a8);
}

