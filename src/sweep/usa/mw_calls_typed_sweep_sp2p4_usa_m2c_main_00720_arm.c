/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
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
 target_02002878();
 target_02018698();
 target_02019f64();
 target_020b6020();
extern M2C_UNK target_020c09b8;
s32 target_02019878();

M2C_UNK ** main_0201988c_usa_m2c_sweep_sp2p4_byte(M2C_UNK **arg0) {
    *arg0 = &target_020c09b8;
    target_02019f64();
    target_020b6020(((void *)arg0) + 0xF54, 0x10, 0x5C, target_02019878);
    target_020b6020(((void *)arg0) + 0x994, 0x10, 0x5C, target_02019878);
    target_02018698(((void *)arg0) + 0x944);
    target_02018698(((void *)arg0) + 0x8F4);
    return arg0;
}

M2C_UNK ** main_020198f8_usa_m2c_sweep_sp2p4_byte(M2C_UNK **arg0) {
    *arg0 = &target_020c09b8;
    target_02019f64();
    target_020b6020(((void *)arg0) + 0xF54, 0x10, 0x5C, target_02019878);
    target_020b6020(((void *)arg0) + 0x994, 0x10, 0x5C, target_02019878);
    target_02018698(((void *)arg0) + 0x944);
    target_02018698(((void *)arg0) + 0x8F4);
    target_02002878(arg0);
    return arg0;
}

