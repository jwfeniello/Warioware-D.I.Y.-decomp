/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_ShutdownFriendsMatch ov030_022171ec_usa_m2c_register_sweep_sp2p4_natural_o2p
#define gpSetCallback target_0205d4f0
#define gpDestroy target_0205d4a0
#define gpProcess target_0205d4bc
#define qr2_shutdown target_020711e4
#define DWCi_ShutdownLogin target_0221859c
/* NAMES END */

typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

M2C_UNK gpDestroy();
M2C_UNK gpProcess();
M2C_UNK gpSetCallback();
M2C_UNK target_0206a830();
M2C_UNK target_0206c62c();
M2C_UNK qr2_shutdown();
M2C_UNK target_0207406c();
M2C_UNK DWCi_ShutdownLogin();
M2C_UNK target_022198dc();
M2C_UNK target_0221a7bc();
M2C_UNK target_0221a7d0();
M2C_UNK target_0221a9cc();
M2C_UNK target_0221c724();
M2C_UNK target_022222dc();
extern void *target_02252874;

void DWC_ShutdownFriendsMatch(void) {
    if (target_02252874 == NULL) {
        return;
    }
    if (M2C_FIELD(target_02252874, s32 *, 0x388) != 0) {
        qr2_shutdown();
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
        gpSetCallback(target_02252874 + 0x1C, 0, NULL, 0);
        gpSetCallback(target_02252874 + 0x1C, 3, NULL, 0);
        gpSetCallback(target_02252874 + 0x1C, 1, NULL, 0);
        gpSetCallback(target_02252874 + 0x1C, 2, NULL, 0);
        gpProcess(target_02252874 + 0x1C);
        gpDestroy(target_02252874 + 0x1C);
        M2C_FIELD(target_02252874, s32 *, 0x1C) = 0;
    }
    DWCi_ShutdownLogin();
    target_022198dc();
    target_0221c724();
    target_022222dc();
    if (M2C_FIELD(target_02252874, s32 *, 0) != 0) {
        target_0206c62c();
        M2C_FIELD(target_02252874, s32 *, 0) = 0;
    }
    target_02252874 = NULL;
}

