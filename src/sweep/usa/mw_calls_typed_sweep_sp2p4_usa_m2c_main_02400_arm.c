/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemCopyBytes target_020a8c44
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
 MemCopyBytes();
extern M2C_UNK target_020c47d4;
s32 target_020a67b8();

s32 main_0205cbfc_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    s32 sp0;

    if (target_020a67b8(((void *)arg0) + 0x138, &target_020c47d4, &sp0) != 1) {
        return -1;
    }
    return sp0;
}

void main_0205cc24_usa_m2c_sweep_sp2p4_byte(void *arg0, u8 *arg1, s32 arg2) {
    s32 temp_r0;
    s32 temp_r3;
    s32 var_r4;

    if (arg2 == 0) {
        return;
    }
    temp_r3 = M2C_FIELD(arg0, s32 *, 0x144);
    if (temp_r3 >= 0xA) {
        return;
    }
    var_r4 = 0xA - temp_r3;
    if (var_r4 >= arg2) {
        var_r4 = arg2;
    }
    MemCopyBytes(((void *)arg0) + 0x138 + temp_r3, arg1, var_r4);
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x144) + var_r4;
    M2C_FIELD(arg0, s32 *, 0x144) = temp_r0;
    M2C_FIELD((((void *)arg0) + temp_r0), s8 *, 0x138) = 0;
}

