
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern M2C_UNK target_0224f958;
extern s32 target_02211974();
extern void *target_022527f8;

void ov030_02213a8c_usa_m2c_verified_sweep_sp2p4_natural(void) {
    if (target_022527f8 == NULL) {
        return;
    }
    target_02211974(target_022527f8 + 8);
    M2C_FIELD(target_022527f8, M2C_UNK (**)(M2C_UNK *, void *, M2C_UNK), 4)(&target_0224f958, target_022527f8, 0);
    target_022527f8 = NULL;
}

