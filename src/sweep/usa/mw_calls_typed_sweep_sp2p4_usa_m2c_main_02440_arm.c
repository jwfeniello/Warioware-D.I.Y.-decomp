/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetField00 target_0204f800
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 target_020549a0();
 target_02060af8();
s32 GetField00();
u32 target_02054da8();

s32 main_02060ce8_usa_m2c_sweep_sp2p4_byte(s32 **arg0, void *arg1, s8 *arg2, s32 arg3) {
    s32 *temp_r4;
    s32 temp_r0;
    s32 var_r5;
    s32 var_r6;
    u32 temp_r0_2;

    temp_r4 = *arg0;
    var_r6 = arg3;
    var_r5 = 0;
    if (var_r6 == 0) {
        return 0;
    }
    if (((M2C_FIELD(arg1, s32 *, 0x34) - M2C_FIELD(arg1, s32 *, 0x38)) == 0) && (GetField00(M2C_FIELD(arg1, s32 *, 0x3C)) == 0)) {
        if (var_r6 <= (s32) (target_02054da8(M2C_FIELD(arg1, s32 *, 8), M2C_FIELD(arg1, u16 *, 0xC)) - 0x17)) {
            target_020549a0(M2C_FIELD(arg1, s32 *, 8), M2C_FIELD(arg1, u16 *, 0xC), ((void *)temp_r4) + 0x220, arg2, var_r6, 1);
            var_r5 = var_r6;
            var_r6 = 0;
        } else {
            temp_r0_2 = target_02054da8(M2C_FIELD(arg1, s32 *, 8), M2C_FIELD(arg1, u16 *, 0xC));
            if (temp_r0_2 > 0x17U) {
                var_r5 = temp_r0_2 - 0x17;
                target_020549a0(M2C_FIELD(arg1, s32 *, 8), M2C_FIELD(arg1, u16 *, 0xC), ((void *)temp_r4) + 0x220, arg2, var_r5, 1);
                var_r6 -= var_r5;
            }
        }
    }
    if (var_r6 != 0) {
        temp_r0 = target_02060af8(arg0, ((void *)arg1) + 0x2C, &arg2[var_r5], var_r6);
        if (temp_r0 != 0) {
            return temp_r0;
        }
    }
    return 0;
}

