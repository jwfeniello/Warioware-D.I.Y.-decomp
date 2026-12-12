/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetObjectAndPlaySound_A ov027_021dfc3c_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ResetObjectAndPlaySound_B ov027_021dfee8_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ResetObjectAndPlaySound_C ov027_021e00e8_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ClearCallbacksAndSceneFlag ov027_021e08ec_usa_m2c_consensus_sweep_sp2p4_aggregate
#define PlaySoundEffect target_02005ba4
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_020bfc00;
void PlaySoundEffect(void *, s32);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);

void ResetObjectAndPlaySound_A(void *arg0, void *arg1) {
    ActivateButtonAndPlaySound(arg0, arg1, 0U, 0, 0);
    M2C_FIELD(arg1, Copy2 *, 0x74) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    M2C_FIELD(arg1, Copy2 *, 0x5c) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    PlaySoundEffect(arg0 + 0xD154, 0x39);
}

void ResetObjectAndPlaySound_B(void *arg0, void *arg1) {
    ActivateButtonAndPlaySound(arg0, arg1, 0U, 0, 0);
    M2C_FIELD(arg1, Copy2 *, 0x74) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    M2C_FIELD(arg1, Copy2 *, 0x5c) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    PlaySoundEffect(arg0 + 0xD154, 0x39);
}

void ResetObjectAndPlaySound_C(void *arg0, void *arg1) {
    ActivateButtonAndPlaySound(arg0, arg1, 0U, 0, 0);
    M2C_FIELD(arg1, Copy2 *, 0x74) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    M2C_FIELD(arg1, Copy2 *, 0x5c) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    PlaySoundEffect(arg0 + 0xD154, 0x39);
}

void ClearCallbacksAndSceneFlag(void *arg0, void *arg1) {
    M2C_FIELD(arg1, Copy2 *, 0x74) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    M2C_FIELD(arg1, Copy2 *, 0x5c) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    M2C_FIELD(arg0, s8 *, 0xD19C) = 0;
}

