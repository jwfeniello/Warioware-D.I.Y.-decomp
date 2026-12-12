/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ActivateRecordButtonAndRefresh ov007_021e032c_usa_m2c_records_sweep_sp2p4_natural_s
#define HandleRecordButtonSound ov007_021e0414_usa_m2c_records_sweep_sp2p4_natural_s
#define PlaySoundEffect target_02005ba4
#define ActivateButtonAndPlaySound target_02037bd4
#define InitTempoTiming target_020346e8
#define HideBgLayers_021e2bb4 target_021e2bb4
#define RefreshSelectedRecordTempo target_021e38dc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

struct Data_InitTempoTiming_arg0 {
    u32 field_0;
    u8 padding_4[8];
    u32 field_c;
    u8 padding_10[4];
    u32 field_14;
};
struct Data_func_ov007_021e032c_arg0 {
    u8 padding_0[73520];
    u32 field_11f30;
};
struct Data_func_ov007_021e0414_arg0 {
    u8 padding_0[73528];
    u32 field_11f38;
};
struct Data_func_ov007_021e38dc_arg0 {
    u8 padding_0[72768];
    u32 field_11c40;
    u8 padding_11c44[756];
    u32 field_11f38;
};
void PlaySoundEffect(void *, s32);
void InitTempoTiming(struct Data_InitTempoTiming_arg0 *, s32);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
void HideBgLayers_021e2bb4(void *);
void RefreshSelectedRecordTempo(struct Data_func_ov007_021e38dc_arg0 *);

void ActivateRecordButtonAndRefresh(struct Data_func_ov007_021e032c_arg0 *arg0, void *arg1) {
    s32 outgoing_0;

    outgoing_0 = 0;
    ActivateButtonAndPlaySound(arg0, arg1, 0U, 1, outgoing_0);
    HideBgLayers_021e2bb4(arg0);
    PlaySoundEffect(&arg0->padding_0[0x350] + 0xF000, 0x34);
    if ((arg0->field_11f30 != 0) || ((s32) M2C_FIELD(arg0, s32 *, 0x11F28) < 0x3C000)) {
        RefreshSelectedRecordTempo((struct Data_func_ov007_021e38dc_arg0 *) arg0);
        arg0->field_11f30 = 0;
        return;
    }
    InitTempoTiming((struct Data_InitTempoTiming_arg0 *) (&arg0->padding_0[0x314] + 0x11C00), 0);
}

void HandleRecordButtonSound(struct Data_func_ov007_021e0414_arg0 *arg0, void *arg1) {
    s32 outgoing_0;
    u32 temp_r2;

    temp_r2 = arg0->field_11f38;
    switch (temp_r2) {
    case 0:
        outgoing_0 = 0;
        ActivateButtonAndPlaySound(arg0, arg1, 0U, 1, outgoing_0);
        arg0->field_11f38 = 1;
        PlaySoundEffect(&arg0->padding_0[0x350] + 0xF000, 0x34);
        return;
    case 1:
        outgoing_0 = 0;
        ActivateButtonAndPlaySound(arg0, arg1, 0U, 3, outgoing_0);
        arg0->field_11f38 = 2;
        PlaySoundEffect(&arg0->padding_0[0x350] + 0xF000, 0x34);
        return;
    case 2:
        outgoing_0 = 0;
        ActivateButtonAndPlaySound(arg0, arg1, 0U, 5, outgoing_0);
        arg0->field_11f38 = 0;
        PlaySoundEffect(&arg0->padding_0[0x350] + 0xF000, 0x35);
        return;
    }
}

