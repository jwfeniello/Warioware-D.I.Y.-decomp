/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleButtonPressWithSound ov027_021df9f8_usa_m2c_records_members_sweep_sp2p4_natural_s
#define PlaySoundEffect target_02005ba4
#define ActivateButtonAndPlaySound target_02037bd4
#define gSaveManagerHigh target_021cad24
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

struct Data_func_ov027_021df9f8_arg0 {
    u8 padding_0[53600];
    u32 field_d160;
    u32 field_d164;
    u8 field_d168;
};
extern M2C_UNK gSaveManagerHigh;
void PlaySoundEffect(void *, s32);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);

void HandleButtonPressWithSound(struct Data_func_ov027_021df9f8_arg0 *arg0, void *arg1) {
    s32 outgoing_0;
    u32 temp_r2;

    if (arg0->field_d168 != 0) {
        outgoing_0 = 0;
        ActivateButtonAndPlaySound(arg0, arg1, 0U, 2, outgoing_0);
        arg0->field_d168 = 0;
        PlaySoundEffect(&arg0->padding_0[0x154] + 0xD000, 0x35);
        temp_r2 = arg0->field_d160 + 1;
        arg0->field_d164 = temp_r2;
        if ((s32) temp_r2 >= (s32) M2C_FIELD(M2C_FIELD(&gSaveManagerHigh, void **, 0xB2C), u8 *, 0x102)) {
            arg0->field_d164 = 0;
        }
        return;
    }
    outgoing_0 = 0;
    ActivateButtonAndPlaySound(arg0, arg1, 0U, 1, outgoing_0);
    arg0->field_d168 = 1;
    PlaySoundEffect(&arg0->padding_0[0x154] + 0xD000, 0x34);
    arg0->field_d164 = arg0->field_d160;
}

