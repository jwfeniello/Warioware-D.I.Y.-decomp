
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern s32 target_020c77c0;
extern s32 target_020c78b8;
extern s32 target_020c78c0;
extern s32 target_020c78c8;
extern s32 target_020c78d0;
extern s32 target_020c78d8;
extern s32 target_020c78dc;
extern s32 target_020c78ec;
extern s32 target_020c78f8;
s32 target_02055f18(u8 *, M2C_UNK *, M2C_UNK *, M2C_UNK *);
s32 target_020560a0(u8 *, M2C_UNK *, M2C_UNK *, s32);
void target_02077458(void *, s32, s32);
void target_02077540(void *, s32, s32);

s32 main_02077c44_usa_m2c_consensus_abi_sweep_sp2p4_natural(void *arg0) {
    s32 *temp_r3;
    s32 *temp_r3_2;
    s32 *temp_r3_3;
    void *temp_r4;

    temp_r4 = M2C_FIELD(arg0, void **, 8);
    target_02055f18(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &target_020c78b8, M2C_FIELD(temp_r4, s32 **, 0));
    temp_r3 = M2C_FIELD(temp_r4, s32 **, 0xC);
    if (temp_r3 != NULL) {
        target_02055f18(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &target_020c78c0, temp_r3);
    }
    temp_r3_2 = M2C_FIELD(temp_r4, s32 **, 0x10);
    if (temp_r3_2 != NULL) {
        target_02055f18(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &target_020c78c8, temp_r3_2);
    }
    target_020560a0(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &target_020c78d0, M2C_FIELD(temp_r4, s32 *, 0x14));
    target_020560a0(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &target_020c78d8, M2C_FIELD(temp_r4, s32 *, 0x18));
    temp_r3_3 = M2C_FIELD(temp_r4, s32 **, 0x1C);
    if (temp_r3_3 != NULL) {
        target_02055f18(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &target_020c78dc, temp_r3_3);
    }
    target_020560a0(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &target_020c78ec, M2C_FIELD(temp_r4, s32 *, 0x20));
    target_02077540(arg0, M2C_FIELD(temp_r4, s32 *, 0x24), M2C_FIELD(temp_r4, s32 *, 0x28));
    target_020560a0(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &target_020c78f8, M2C_FIELD(temp_r4, s32 *, 0x2C));
    target_02077458(arg0, M2C_FIELD(temp_r4, s32 *, 4), M2C_FIELD(temp_r4, s32 *, 8));
    return 0;
}

s32 main_02077fcc_usa_m2c_consensus_abi_sweep_sp2p4_natural(void *arg0) {
    s32 *temp_r3;
    void *temp_r4;

    temp_r4 = M2C_FIELD(arg0, void **, 8);
    target_02055f18(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &target_020c78b8, M2C_FIELD(temp_r4, s32 **, 0));
    temp_r3 = M2C_FIELD(temp_r4, s32 **, 0xC);
    if (temp_r3 != NULL) {
        target_02055f18(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &target_020c78c0, temp_r3);
    }
    target_020560a0(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &target_020c78d8, 1);
    target_02077458(arg0, M2C_FIELD(temp_r4, s32 *, 4), M2C_FIELD(temp_r4, s32 *, 8));
    return 0;
}

