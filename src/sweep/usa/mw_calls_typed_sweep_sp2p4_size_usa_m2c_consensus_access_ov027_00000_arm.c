/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ToggleEntryFlagAndPlaySound ov027_021df97c_usa_m2c_consensus_access_sweep_sp2p4_deref_u8_s
#define PlaySoundEffect target_02005ba4
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

void PlaySoundEffect();
void ActivateButtonAndPlaySound();

void ToggleEntryFlagAndPlaySound(void *arg0, void *arg1) {
    u8 temp_r4;
    void *temp_r5;

    temp_r4 = M2C_FIELD(arg1, u8 *, 0xBC);
    temp_r5 = arg0 + 0xD169;
    if (*(u8 *)((u8 *)temp_r5 + temp_r4) != 0) {
        ActivateButtonAndPlaySound(arg0, arg1, 0U, 2, 0);
        *(u8 *)((u8 *)temp_r5 + temp_r4) = 0;
        PlaySoundEffect(arg0 + 0xD154, 0x35);
        return;
    }
    ActivateButtonAndPlaySound(arg0, arg1, 0U, 1, 0);
    *(u8 *)((u8 *)temp_r5 + temp_r4) = 1;
    PlaySoundEffect(arg0 + 0xD154, 0x34);
}

