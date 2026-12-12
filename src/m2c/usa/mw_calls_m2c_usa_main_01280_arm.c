/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CountMenuStorageEntries main_0202a29c_usa_m2c
#define HasStorageNotification main_0202a328_usa_m2c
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




s32 CountMenuStorageEntries(s32 arg0, s32 arg1) {
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;

    if (M2C_FIELD((arg0 + arg1), u8 *, 0x6B6) != 0) {
        return 0;
    }
    switch (arg1) {
    case 0:
        if ((u32) M2C_FIELD((arg0 + (arg1 * 3)), u8 *, 0xA8B) >= 7U) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        return var_r0;
    case 1:
        if ((u32) M2C_FIELD((arg0 + (arg1 * 3)), u8 *, 0xA8B) >= 2U) {
            var_r0_2 = 1;
        } else {
            var_r0_2 = 0;
        }
        return var_r0_2;
    case 2:
        if ((u32) M2C_FIELD((arg0 + (arg1 * 3)), u8 *, 0xA8B) >= 2U) {
            var_r0_3 = 1;
        } else {
            var_r0_3 = 0;
        }
        return var_r0_3;
    default:
        return 0;
    }
}

s32 HasStorageNotification(void *arg0) {
    if ((M2C_FIELD(arg0, u8 *, 0x2B23) == 0) && ((u32) M2C_FIELD(arg0, u8 *, 0xA8D) >= 9U)) {
        return 1;
    }
    return 0;
}

