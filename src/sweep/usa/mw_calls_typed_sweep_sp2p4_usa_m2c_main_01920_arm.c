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
 target_01ff81fc();
 target_02002878();
 target_0200c05c();
 target_02011b80();
 target_02012898();
 target_02012908();
 target_02044530();
 target_020b6020();
extern M2C_UNK target_020c2164;

M2C_UNK ** main_02043f0c_usa_m2c_sweep_sp2p4_byte(M2C_UNK **arg0) {
    *arg0 = &target_020c2164;
    target_02044530();
    target_0200c05c(((void *)arg0) + 0x1390);
    target_020b6020(((void *)arg0) + 0xF18, 3, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0xE40);
    target_020b6020(((void *)arg0) + 0xB60, 2, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0xA88);
    target_02012898(((void *)arg0) + 0x918);
    target_02012898(((void *)arg0) + 0x7A8);
    target_02012898(((void *)arg0) + 0x638);
    target_02012908(((void *)arg0) + 0x560);
    target_02012898(((void *)arg0) + 0x3F0);
    target_02012898(((void *)arg0) + 0x280);
    target_02012908(((void *)arg0) + 0x1A8);
    target_01ff81fc(((void *)arg0) + 0x150);
    target_01ff81fc(((void *)arg0) + 0x128);
    target_01ff81fc(((void *)arg0) + 0x100);
    target_01ff81fc(((void *)arg0) + 0xD8);
    target_02011b80(arg0);
    return arg0;
}

M2C_UNK ** main_02043fe8_usa_m2c_sweep_sp2p4_byte(M2C_UNK **arg0) {
    *arg0 = &target_020c2164;
    target_02044530();
    target_0200c05c(((void *)arg0) + 0x1390);
    target_020b6020(((void *)arg0) + 0xF18, 3, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0xE40);
    target_020b6020(((void *)arg0) + 0xB60, 2, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0xA88);
    target_02012898(((void *)arg0) + 0x918);
    target_02012898(((void *)arg0) + 0x7A8);
    target_02012898(((void *)arg0) + 0x638);
    target_02012908(((void *)arg0) + 0x560);
    target_02012898(((void *)arg0) + 0x3F0);
    target_02012898(((void *)arg0) + 0x280);
    target_02012908(((void *)arg0) + 0x1A8);
    target_01ff81fc(((void *)arg0) + 0x150);
    target_01ff81fc(((void *)arg0) + 0x128);
    target_01ff81fc(((void *)arg0) + 0x100);
    target_01ff81fc(((void *)arg0) + 0xD8);
    target_02011b80(arg0);
    target_02002878(arg0);
    return arg0;
}

