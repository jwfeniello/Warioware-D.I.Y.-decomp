/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern M2C_UNK target_02252310;
extern M2C_UNK target_022524c0;
extern M2C_UNK target_022524d4;
extern s32 target_022568b0;
s32 target_02215b50();
u32 target_02215a14();
void target_0224b108();

s32 ov030_0224b160_usa_m2c_abi_sweep_sp2p4_natural(u32 *arg0) {
    if (target_02215b50() != 0) {
        target_0224b108(0x422, &target_022524c0, target_02215a14(0));
        if (arg0 != NULL) {
            *arg0 = 0x16;
        }
        return 1;
    }
    switch (M2C_FIELD(&target_022568b0, s32 *, 4)) {
    case 0:
        target_0224b108(0x429, &target_02252310);
        if (arg0 != NULL) {
            *arg0 = 0x13;
        }
        return 1;
    case 2:
        target_0224b108(0x42E, &target_022524d4);
        if (arg0 != NULL) {
            *arg0 = 0x14;
        }
        return 1;
    default:
        return 0;
    }
}

