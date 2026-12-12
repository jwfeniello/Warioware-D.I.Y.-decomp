/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ActivateControlWithSound ov007_021e2224_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ActivateMenuButtonWithSound ov007_021e24d0_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gNoCallback target_020bfc00
#define ActivateButtonAndPlaySound target_02037bd4
#define PlaySoundEffect target_02005ba4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
void PlaySoundEffect(void *, s32);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);

void ActivateControlWithSound(void *arg0, void *arg1) {
    ActivateButtonAndPlaySound(arg0, arg1, 0U, 0, 0);
    M2C_FIELD(arg1, Copy2 *, 0x74) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
    M2C_FIELD(arg1, Copy2 *, 0x5c) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
    PlaySoundEffect(arg0 + 0xF350, 0x39);
}

void ActivateMenuButtonWithSound(void *arg0, void *arg1) {
    if (M2C_FIELD(arg0, u8 *, 0x11C3C) != 0) {
        ActivateButtonAndPlaySound(arg0, arg1, 0U, 2, 0);
    } else {
        ActivateButtonAndPlaySound(arg0, arg1, 0U, 0, 0);
    }
    M2C_FIELD(arg1, Copy2 *, 0x74) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
    M2C_FIELD(arg1, Copy2 *, 0x5c) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
    M2C_FIELD(arg0, s8 *, 0x11F64) = 0;
    PlaySoundEffect(arg0 + 0xF350, 0x39);
}

