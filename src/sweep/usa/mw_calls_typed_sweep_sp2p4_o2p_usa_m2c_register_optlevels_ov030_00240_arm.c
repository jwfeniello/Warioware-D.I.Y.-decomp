
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

M2C_UNK target_0205d4a0();
M2C_UNK target_0205d4bc();
M2C_UNK target_0205d4f0();
M2C_UNK target_0206a830();
M2C_UNK target_0206c62c();
M2C_UNK target_020711e4();
M2C_UNK target_0207406c();
M2C_UNK target_0221859c();
M2C_UNK target_022198dc();
M2C_UNK target_0221a7bc();
M2C_UNK target_0221a7d0();
M2C_UNK target_0221a9cc();
M2C_UNK target_0221c724();
M2C_UNK target_022222dc();
extern void *target_02252874;

void ov030_022171ec_usa_m2c_register_sweep_sp2p4_natural_o2p(void) {
    if (target_02252874 == NULL) {
        return;
    }
    if (M2C_FIELD(target_02252874, s32 *, 0x388) != 0) {
        target_020711e4();
        M2C_FIELD(target_02252874, s32 *, 0x388) = 0;
    }
    M2C_FIELD(target_02252874, s8 *, 0x390) = 0;
    if (M2C_FIELD(target_02252874, s32 *, 0x45C) != 0) {
        target_0207406c();
        M2C_FIELD(target_02252874, s32 *, 0x45C) = 0;
    }
    target_0221a9cc();
    target_0221a7bc();
    target_0206a830();
    target_0221a7d0();
    if (M2C_FIELD(target_02252874, s32 *, 0x1C) != 0) {
        target_0205d4f0(target_02252874 + 0x1C, 0, NULL, 0);
        target_0205d4f0(target_02252874 + 0x1C, 3, NULL, 0);
        target_0205d4f0(target_02252874 + 0x1C, 1, NULL, 0);
        target_0205d4f0(target_02252874 + 0x1C, 2, NULL, 0);
        target_0205d4bc(target_02252874 + 0x1C);
        target_0205d4a0(target_02252874 + 0x1C);
        M2C_FIELD(target_02252874, s32 *, 0x1C) = 0;
    }
    target_0221859c();
    target_022198dc();
    target_0221c724();
    target_022222dc();
    if (M2C_FIELD(target_02252874, s32 *, 0) != 0) {
        target_0206c62c();
        M2C_FIELD(target_02252874, s32 *, 0) = 0;
    }
    target_02252874 = NULL;
}

