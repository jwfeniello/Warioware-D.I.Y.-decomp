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
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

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
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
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

