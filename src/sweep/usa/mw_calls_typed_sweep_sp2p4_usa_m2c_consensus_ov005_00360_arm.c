/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetTransferEntryCappedCounter ov005_021f0774_usa_m2c_consensus_sweep_sp2p4_natural
#define GetCappedSceneCounter target_021f08d0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK target_021a4d24;
extern void *target_021a2b90;
u32 GetCappedSceneCounter(s32);

s32 GetTransferEntryCappedCounter(void *arg0) {
    u8 temp_r4;
    void *temp_r5;

    temp_r5 = target_021a2b90;
    if (M2C_FIELD(temp_r5, s32 *, 0x1BC4) == 0) {
        return 0;
    }
    if ((M2C_FIELD(temp_r5, u8 *, 0x1D74) != 0) && (M2C_FIELD(temp_r5, s32 *, 0x1D7C) == GetCappedSceneCounter((s32) arg0))) {
        return 1;
    }
    if (M2C_FIELD(target_021a2b90, u8 *, 0x1D58) != 0) {
        return 1;
    }
    temp_r4 = M2C_FIELD(&target_021a4d24, u8 *, 0xD7F);
    if (temp_r4 == GetCappedSceneCounter((s32) arg0)) {
        return 1;
    }
    return 0;
}

