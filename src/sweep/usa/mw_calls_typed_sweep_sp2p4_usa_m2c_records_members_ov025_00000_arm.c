/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateScrollListSceneState ov025_021ed17c_usa_m2c_records_members_sweep_sp2p4_natural
#define SetTrackTempoAndShowControl ov025_021ed61c_usa_m2c_records_members_sweep_sp2p4_natural
#define PlaySoundEffect target_02005ba4
#define LoadTileResourceAt target_02008fac
#define SetWidgetSpritePriority target_0200a90c
#define SetControlVisibility target_0200ea20
#define SetTrackTempoAndPitch target_021e42ec
#define SetAnimationIfChanged target_0200aa6c
#define UpdateScrollOffsetFromWidgetY target_021efc74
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

struct Data_LoadTileResourceAt_arg2 {
    u8 padding_0[4];
    u32 field_4;
    u16 field_8;
};
struct Data_SetWidgetSpritePriority_arg0 {
    u8 padding_0[12];
    s32 field_c;
    s32 field_10;
    u16 field_14;
};
struct Data_SetAnimationIfChanged_arg0 {
    u8 padding_0[120];
    s16 field_78;
};
struct Data_SetControlVisibility_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_func_ov025_021ed17c_arg0 {
    u8 padding_0[266740];
    u32 field_411f4;
    u8 padding_411f8[15848];
    u8 field_44fe0;
    u8 padding_44fe1[25];
    u8 field_44ffa;
};
struct Data_func_ov025_021ed61c_arg0 {
    u8 padding_0[282618];
    u8 field_44ffa;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_021a0af8;
extern M2C_UNK target_021a0b48;
void PlaySoundEffect(void *, s32);
void LoadTileResourceAt(void *, s32, struct Data_LoadTileResourceAt_arg2 *);
void SetWidgetSpritePriority(struct Data_SetWidgetSpritePriority_arg0 *);
void SetAnimationIfChanged(struct Data_SetAnimationIfChanged_arg0 *, s32);
void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
void SetTrackTempoAndPitch(void *, void *);
void UpdateScrollOffsetFromWidgetY(void *);

void UpdateScrollListSceneState(struct Data_func_ov025_021ed17c_arg0 *arg0, s32 arg1) {
    s32 temp_r4;

    temp_r4 = arg1 >> 0xC;
    UpdateScrollOffsetFromWidgetY(arg0);
    if (temp_r4 >= 6) {
        SetControlVisibility((struct Data_SetControlVisibility_arg0 *) &arg0->padding_411f8[0x26E4], 1);
        SetWidgetSpritePriority((struct Data_SetWidgetSpritePriority_arg0 *) &arg0->padding_411f8[0x27AC]);
    }
    if ((arg0->field_44fe0 != 0) && (temp_r4 >= 6)) {
        LoadTileResourceAt(&target_021a0af8, 0, (struct Data_LoadTileResourceAt_arg2 *) &arg0->padding_411f8[0x15D4]);
        LoadTileResourceAt(&target_021a0b48, 0, (struct Data_LoadTileResourceAt_arg2 *) (&arg0->padding_0[0x7E0] + 0x42000));
        arg0->field_44fe0 = 0;
    }
    if (temp_r4 < 0x4C) {
        return;
    }
    SetAnimationIfChanged((struct Data_SetAnimationIfChanged_arg0 *) &arg0->padding_411f8[0x1C2C], (s32) (s16) (arg0->field_411f4 + 0x21));
    if (arg0->field_44ffa != 0) {
        return;
    }
    PlaySoundEffect(&arg0->padding_0[0xFF0] + 0x44000, 0x11E);
    SetTrackTempoAndPitch(arg0, &arg0->padding_0[0xFF0] + 0x44000);
    arg0->field_44ffa = 1;
}

void SetTrackTempoAndShowControl(struct Data_func_ov025_021ed61c_arg0 *arg0, s32 arg1) {
    s32 temp_r5;

    temp_r5 = arg1 >> 0xC;
    if ((arg0->field_44ffa == 0) && (temp_r5 >= 0x6E)) {
        PlaySoundEffect(&arg0->padding_0[0xFF0] + 0x44000, 0x11D);
        SetTrackTempoAndPitch(arg0, &arg0->padding_0[0xFF0] + 0x44000);
        arg0->field_44ffa = 1;
    }
    if (temp_r5 < 0x15) {
        return;
    }
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) &arg0->padding_0[0x438DC], 1);
    SetWidgetSpritePriority((struct Data_SetWidgetSpritePriority_arg0 *) &arg0->padding_0[0x439A4]);
}

