/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ActivateControlResetMotionA ov007_021e1848_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ActivateControlResetMotionB ov007_021e19ec_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gNoCallback target_020bfc00
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);

void ActivateControlResetMotionA(void *arg0, void *arg1) {
    ActivateButtonAndPlaySound(arg0, arg1, 0U, 0, 0);
    M2C_FIELD(arg1, Copy2 *, 0x74) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
    M2C_FIELD(arg1, Copy2 *, 0x7c) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
    M2C_FIELD(arg1, Copy2 *, 0x5c) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
}

void ActivateControlResetMotionB(void *arg0, void *arg1) {
    ActivateButtonAndPlaySound(arg0, arg1, 0U, 0, 0);
    M2C_FIELD(arg1, Copy2 *, 0x74) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
    M2C_FIELD(arg1, Copy2 *, 0x7c) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
    M2C_FIELD(arg1, Copy2 *, 0x5c) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
}

