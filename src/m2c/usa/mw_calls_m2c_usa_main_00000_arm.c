/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CountUtf8Characters main_02001174_usa_m2c
#define SetDtcmFlag2000 main_02001140_usa_m2c
#define SetDtcmFlagAndCall main_02001114_usa_m2c
#define ClearField1D target_02027d28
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


 ClearField1D();
extern M2C_UNK target_027e0000;
extern void *target_021a2cd4;

s32 CountUtf8Characters(u8 *arg0) {
    s32 var_r2;
    u8 *var_r0;
    u8 temp_r1;

    var_r0 = arg0;
    var_r2 = 0;
loop_1:
    temp_r1 = *var_r0;
    if (temp_r1 != 0) {
        if ((u32) temp_r1 <= 0x7FU) {
            var_r2 += 1;
            var_r0 += 1;
        } else if ((u32) temp_r1 <= 0xBFU) {
            var_r0 += 1;
        } else if ((u32) temp_r1 <= 0xDFU) {
            var_r2 += 1;
            var_r0 += 2;
        } else if ((u32) temp_r1 <= 0xEFU) {
            var_r2 += 1;
            var_r0 += 3;
        } else if ((u32) temp_r1 <= 0xF7U) {
            var_r2 += 1;
            var_r0 += 4;
        } else if ((u32) temp_r1 <= 0xFDU) {
            var_r0 += 5;
            var_r2 += 1;
        } else {
            var_r0 += 1;
        }
        goto loop_1;
    }
    return var_r2;
}

void SetDtcmFlag2000(void) {
    M2C_FIELD(&target_027e0000, s32 *, 0x3FF8) = (s32) (M2C_FIELD(&target_027e0000, s32 *, 0x3FF8) | 0x2000);
}

void SetDtcmFlagAndCall(void) {
    M2C_FIELD(&target_027e0000, s32 *, 0x3FF8) = (s32) (M2C_FIELD(&target_027e0000, s32 *, 0x3FF8) | 1);
    ClearField1D(&target_021a2cd4);
}

