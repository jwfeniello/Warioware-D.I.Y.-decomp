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
 target_02005b70();
 target_0200cd04();
extern M2C_UNK target_020c2244;
extern M2C_UNK target_020c94f4;

M2C_UNK ** main_02045da8_usa_m2c_sweep_sp2p4_byte(M2C_UNK **arg0) {
    *arg0 = &target_020c2244;
    M2C_FIELD(&target_020c94f4, s8 *, 0x258) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x25C) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x260) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x264) = 0;
    M2C_FIELD(&target_020c94f4, s8 *, 0x259) = 1;
    target_02005b70(((void *)arg0) + 0xC0);
    target_0200cd04(((void *)arg0) + 0x24);
    return arg0;
}

M2C_UNK ** main_02045df8_usa_m2c_sweep_sp2p4_byte(M2C_UNK **arg0) {
    *arg0 = &target_020c2244;
    M2C_FIELD(&target_020c94f4, s8 *, 0x258) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x25C) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x260) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x264) = 0;
    M2C_FIELD(&target_020c94f4, s8 *, 0x259) = 1;
    target_02005b70(((void *)arg0) + 0xC0);
    target_0200cd04(((void *)arg0) + 0x24);
    target_02002878(arg0);
    return arg0;
}

