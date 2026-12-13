
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern s32 target_0224f114;
extern s32 target_022567fc;
s32 target_02249994(s32 **, s32 *, s32 *, s32 *, s32, M2C_UNK *);
s32 target_02249d3c(s32 *, s32);

s32 ov030_02249d9c_usa_m2c_stackargs_sweep_sp2p4_natural(s32 arg0) {
    s32 *outgoing_4;
    s32 outgoing_0;
    s32 *spC;
    s32 sp8;

    outgoing_0 = 0x80;
    outgoing_4 = 0;
    if (target_02249994(&spC, &sp8, &target_0224f114, &target_022567fc, outgoing_0, outgoing_4) == 0) {
        return 0;
    }
    M2C_FIELD(spC, s32 *, 4) = 1;
    M2C_FIELD(spC, s32 *, 0x10) = arg0;
    if (target_02249d3c(spC, sp8) != 0) {
        return 1;
    }
    return 0;
}

