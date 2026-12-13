
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern M2C_UNK target_0224f760;
extern M2C_UNK target_0224f770;
extern M2C_UNK target_0224f78c;
extern M2C_UNK target_0224f7ac;
extern s8 *target_02252768;
s32 target_0220ffec(void);
void target_02211974(s8 *);

void ov030_02212640_usa_m2c_consensus_abi_sweep_sp2p4_natural(void) {
    M2C_UNK (*temp_r4)(M2C_UNK *, s8 *, M2C_UNK);
    s8 *temp_r1;
    s8 *temp_r1_2;

    temp_r4 = M2C_FIELD(M2C_FIELD(&target_02252768, s8 **, 0), M2C_UNK (**)(M2C_UNK *, s8 *, M2C_UNK), 0x110C);
    if (M2C_FIELD(&target_02252768, s8 **, 0x14) != NULL) {
        target_02211974(M2C_FIELD(&target_02252768, s8 **, 0x14));
        temp_r4(&target_0224f760, M2C_FIELD(&target_02252768, s8 **, 0x14), 0);
        M2C_FIELD(&target_02252768, s8 **, 0x14) = NULL;
    }
    target_0220ffec();
    if (M2C_FIELD(&target_02252768, s8 **, 0) == NULL) {
        return;
    }
    temp_r1 = M2C_FIELD(M2C_FIELD(&target_02252768, s8 **, 0), s8 **, 0x1114);
    if (temp_r1 != NULL) {
        temp_r4(&target_0224f770, temp_r1, 0);
        M2C_FIELD(M2C_FIELD(&target_02252768, s8 **, 0), s8 **, 0x1114) = NULL;
    }
    temp_r1_2 = M2C_FIELD(M2C_FIELD(&target_02252768, s8 **, 0), s8 **, 0x1118);
    if (temp_r1_2 != NULL) {
        temp_r4(&target_0224f78c, temp_r1_2, 0);
        M2C_FIELD(M2C_FIELD(&target_02252768, s8 **, 0), s8 **, 0x1118) = NULL;
    }
    temp_r4(&target_0224f7ac, M2C_FIELD(&target_02252768, s8 **, 0), 0);
    M2C_FIELD(&target_02252768, s8 **, 0) = NULL;
}

