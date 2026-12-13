/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayMicrogameWonSound main_0203411c_usa_m2c_consensus_sweep_sp2p4_byte
#define PlayMicrogameLostSound main_02034144_usa_m2c_consensus_sweep_sp2p4_byte
#define PlaySoundEffect target_02005ba4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

void PlaySoundEffect(void *, s32);

void PlayMicrogameWonSound(void *arg0) {
    s16 temp_r1;

    temp_r1 = M2C_FIELD(arg0, s16 *, 0x1180);
    if (temp_r1 == -1) {
        return;
    }
    PlaySoundEffect(((void *)arg0) + 0x10D0, (s32) temp_r1);
}

void PlayMicrogameLostSound(void *arg0) {
    s16 temp_r1;

    temp_r1 = M2C_FIELD(arg0, s16 *, 0x1182);
    if (temp_r1 == -1) {
        return;
    }
    PlaySoundEffect(((void *)arg0) + 0x10D0, (s32) temp_r1);
}

