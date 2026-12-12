/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectEntryAndPlaySound ov009_021dff60_usa_m2c_consensus_sweep_sp2p4_aggregate_s
#define gNoCallback target_020bfc00
#define PlaySoundEffect target_02005ba4
#define PlaySoundEffectAlt target_02005bb0
#define SetEntryAnimation target_02011960
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
void PlaySoundEffect(void *, s32);
void PlaySoundEffectAlt(void *, s32);
void SetEntryAnimation(void *, s32, s32);

void SelectEntryAndPlaySound(s32 arg0, void *arg1) {
    s32 var_r4;

    var_r4 = 1;
    M2C_FIELD(arg1, Copy2 *, 0x74) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
    M2C_FIELD(arg1, Copy2 *, 0x5c) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
    do {
        SetEntryAnimation((void *) ((var_r4 * 0x170) + (arg0 + 0xD4C8)), 0, 0);
        var_r4 += 1;
    } while (var_r4 <= 9);
    PlaySoundEffectAlt(arg0 + 0x120, 8);
    PlaySoundEffect(arg0 + 0x120, 0x2D);
}

