/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetAnimationAndClearSceneFlag_021eec68 ov017_021eec68_usa_m2c_consensus_sweep_sp2p4_aggregate
#define OpenEditorSubPanelForMode ov017_021eeca0_usa_m2c_consensus_sweep_sp2p4_aggregate
#define UpdateAnimationTimer target_0200d814
#define BuildRotatedStampImage target_021f0180
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_020bfc00;
void UpdateAnimationTimer(void *);
void target_021efc38(void *, s32);
void BuildRotatedStampImage(void *, s32);
void target_021f0d50(void *, s32);

void ResetAnimationAndClearSceneFlag_021eec68(void *arg0, void *arg1) {
    M2C_FIELD(arg1, Copy2 *, 0xa4) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    UpdateAnimationTimer(arg1 + 0x24);
    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) & ~0x80);
}

void OpenEditorSubPanelForMode(void *arg0, void *arg1) {
    s16 temp_r1;

    M2C_FIELD(arg1, Copy2 *, 0xa4) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    temp_r1 = M2C_FIELD(arg0, s16 *, 0x2C62);
    switch (temp_r1) {
    case 6:
        BuildRotatedStampImage(arg0, 0x38);
        return;
    case 7:
        target_021f0d50(arg0, 0x38);
        return;
    default:
        target_021efc38(arg0, 0x38);
        return;
    }
}

