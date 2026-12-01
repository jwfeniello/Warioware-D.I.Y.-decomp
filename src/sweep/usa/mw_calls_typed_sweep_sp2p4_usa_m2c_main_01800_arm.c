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
 target_02011b80();
 target_02012898();
 target_02012908();
 target_0203dc58();
 target_020b6020();
M2C_UNK target_0203d6e4();
extern M2C_UNK target_020c1d70;

M2C_UNK ** main_0203d70c_usa_m2c_sweep_sp2p4_byte(M2C_UNK **arg0) {
    *arg0 = &target_020c1d70;
    target_0203dc58();
    target_02005b70(((void *)arg0) + 0x99B8);
    target_02012898(((void *)arg0) + 0x9814);
    target_02012898(((void *)arg0) + 0x96A4);
    target_02012898(((void *)arg0) + 0x9534);
    target_020b6020(((void *)arg0) + 0x89B4, 8, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x88DC);
    target_02012908(((void *)arg0) + 0x8804);
    target_02012898(((void *)arg0) + 0x8694);
    target_02012898(((void *)arg0) + 0x8524);
    target_020b6020(((void *)arg0) + 0xE8, 0x5B, 0x174, target_0203d6e4);
    target_02011b80(arg0);
    return arg0;
}

M2C_UNK ** main_0203d7c8_usa_m2c_sweep_sp2p4_byte(M2C_UNK **arg0) {
    *arg0 = &target_020c1d70;
    target_0203dc58();
    target_02005b70(((void *)arg0) + 0x99B8);
    target_02012898(((void *)arg0) + 0x9814);
    target_02012898(((void *)arg0) + 0x96A4);
    target_02012898(((void *)arg0) + 0x9534);
    target_020b6020(((void *)arg0) + 0x89B4, 8, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x88DC);
    target_02012908(((void *)arg0) + 0x8804);
    target_02012898(((void *)arg0) + 0x8694);
    target_02012898(((void *)arg0) + 0x8524);
    target_020b6020(((void *)arg0) + 0xE8, 0x5B, 0x174, target_0203d6e4);
    target_02011b80(arg0);
    target_02002878(arg0);
    return arg0;
}

