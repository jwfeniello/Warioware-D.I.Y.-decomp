/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTransferRecordScrollAnimation ov005_021f7120_usa_m2c_consensus_sweep_sp2p4_aggregate_s
#define ResetControlMotionAndFlagScrolling ov005_021f7850_usa_m2c_consensus_sweep_sp2p4_aggregate_s
#define gNoCallback target_020bfc00
#define IsTransferRecordScrolling target_021f2d08
#define DynamicCast target_020b6384
#define SetEntryAnimation target_02011960
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
extern s32 target_020c0544;
extern s32 target_020c0588;
s32 DynamicCast(s32 *, M2C_UNK *, M2C_UNK *, s32);
s32 IsTransferRecordScrolling(void *);
void SetEntryAnimation(void *, s32, s32);

void UpdateTransferRecordScrollAnimation(void *arg0, void *arg1) {
    void *var_r0;

    var_r0 = arg1;
    if (arg1 != NULL) {
        var_r0 = (void *) DynamicCast((s32 *) var_r0, &target_020c0544, &target_020c0588, -1);
    }
    SetEntryAnimation(var_r0, 0, 0);
    M2C_FIELD(arg1, Copy2 *, 0x74) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
    M2C_FIELD(arg1, Copy2 *, 0x7c) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
    M2C_FIELD(arg1, Copy2 *, 0x5c) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
    if (IsTransferRecordScrolling(arg0) != 0) {
        M2C_FIELD(arg0, u8 *, 0x264C) = (u8) (M2C_FIELD(arg0, u8 *, 0x264C) | 0x80);
    }
}

void ResetControlMotionAndFlagScrolling(void *arg0, void *arg1) {
    M2C_FIELD(arg1, Copy2 *, 0x74) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
    M2C_FIELD(arg1, Copy2 *, 0x7c) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
    M2C_FIELD(arg1, Copy2 *, 0x5c) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
    if (IsTransferRecordScrolling(arg0) != 0) {
        M2C_FIELD(arg0, u8 *, 0x264C) = (u8) (M2C_FIELD(arg0, u8 *, 0x264C) | 0x80);
    }
}

