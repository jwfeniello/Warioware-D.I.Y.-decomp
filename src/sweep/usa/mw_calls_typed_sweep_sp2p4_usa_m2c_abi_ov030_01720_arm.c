
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern s32 target_02249994();
extern s32 target_02249d3c();
extern s32 target_0224f114;
extern s32 target_022567fc;

s32 ov030_02249d9c_usa_m2c_abi_sweep_sp2p4_natural(s32 arg0) {
    s32 *spC;
    s32 sp8;

    if (target_02249994(&spC, &sp8, &target_0224f114, &target_022567fc, 0x80, NULL) == 0) {
        return 0;
    }
    M2C_FIELD(spC, s32 *, 4) = 1;
    M2C_FIELD(spC, s32 *, 0x10) = arg0;
    if (target_02249d3c(spC, sp8) != 0) {
        return 1;
    }
    return 0;
}

