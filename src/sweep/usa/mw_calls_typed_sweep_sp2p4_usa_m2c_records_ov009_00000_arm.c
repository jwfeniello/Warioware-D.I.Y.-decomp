/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScrollListDownStep ov009_021dfa24_usa_m2c_records_sweep_sp2p4_natural
#define PlaySoundEffect target_02005ba4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

struct Data_func_ov009_021dfa24_arg0 {
    u8 padding_0[70232];
    u32 field_11258;
    u8 padding_1125c[8];
    u32 field_11264;
    u32 field_11268;
    u32 field_1126c;
    u32 field_11270;
    u32 field_11274;
};
void PlaySoundEffect(void *, s32);

void ScrollListDownStep(struct Data_func_ov009_021dfa24_arg0 *arg0) {
    s32 temp_r1_2;
    u32 temp_lr;
    u32 temp_r1;

    temp_r1 = arg0->field_11274 - 1;
    arg0->field_11274 = temp_r1;
    if ((s32) temp_r1 >= 0) {
        return;
    }
    temp_lr = arg0->field_11268;
    arg0->field_11268 = temp_lr + 0x13;
    arg0->field_1126c = arg0->field_11264;
    temp_r1_2 = (arg0->field_11258 - 7) * 0x13;
    if ((s32) arg0->field_11268 > temp_r1_2) {
        arg0->field_11268 = (u32) temp_r1_2;
    }
    arg0->field_11270 = 8;
    arg0->field_11274 = 8;
    if (temp_lr == arg0->field_11268) {
        return;
    }
    PlaySoundEffect(&arg0->padding_0[0x120], 5);
}

