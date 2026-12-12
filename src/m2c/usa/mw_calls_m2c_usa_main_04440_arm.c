/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Strlen_020ab40c main_020ab40c_usa_m2c
#define GetFileStreamPosition main_020a8694_usa_m2c
#define RandLcg main_020ab214_usa_m2c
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


extern s32 target_021de1a0;
extern u32 target_020c8370;

s32 Strlen_020ab40c(u8 *arg0) {
    s32 var_r2;
    s8 temp_r1;
    u8 *var_r0;

    var_r0 = arg0;
    var_r2 = -1;
    do {
        temp_r1 = *var_r0;
        var_r0 += 1;
        var_r2 += 1;
    } while (temp_r1 != 0);
    return var_r2;
}

s32 GetFileStreamPosition(void *arg0) {
    s32 var_r0;
    u32 temp_ip;

    if (((u32) (u8) ((u8) ((u32) (M2C_FIELD(arg0, s32 *, 4) << 0x16) >> 0x1D) + 0xFF) > 1U) || (M2C_FIELD(arg0, u8 *, 0xD) != 0)) {
        target_021de1a0 = 0x28;
        return -1;
    }
    temp_ip = (u32) (M2C_FIELD(arg0, s32 *, 8) << 0x1D) >> 0x1D;
    if (temp_ip == 0) {
        return M2C_FIELD(arg0, s32 *, 0x18);
    }
    var_r0 = M2C_FIELD(arg0, s32 *, 0x34) + (M2C_FIELD(arg0, s32 *, 0x24) - M2C_FIELD(arg0, s32 *, 0x1C));
    if (temp_ip >= 3U) {
        var_r0 -= temp_ip - 2;
    }
    return var_r0;
}

s32 RandLcg(void) {
    u32 temp_r0;

    temp_r0 = (target_020c8370 * 0x41C64E6D) + 0x3039;
    target_020c8370 = temp_r0;
    return 0x7FFF & (temp_r0 >> 0x10);
}

