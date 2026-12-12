/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetCallbackAndClearFlags ov018_021f0e2c_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ResetSoundControlState ov018_021f18f4_usa_m2c_consensus_sweep_sp2p4_aggregate
#define SetSoundEditorMode target_021f66a4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_020bfc00;
void SetSoundEditorMode(void *, u32);

void ResetCallbackAndClearFlags(void *arg0, void *arg1) {
    M2C_FIELD(arg1, Copy2 *, 0xb4) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) & ~0x80);
    M2C_FIELD(arg0, s8 *, 0x22457) = 0;
}

void ResetSoundControlState(void *arg0, void *arg1) {
    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) & ~0x80);
    M2C_FIELD(arg0, s8 *, 0x22456) = 0;
    M2C_FIELD(arg1, Copy2 *, 0xb4) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    SetSoundEditorMode(arg0, 0U);
}

