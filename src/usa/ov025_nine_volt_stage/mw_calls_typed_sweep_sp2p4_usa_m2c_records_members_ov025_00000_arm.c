/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NineVoltStage_UpdateWonLifeOutro ov025_021ed17c_usa_m2c_records_members_sweep_sp2p4_natural
#define NineVoltStage_UpdateSpeedUp ov025_021ed61c_usa_m2c_records_members_sweep_sp2p4_natural
#define PlaySoundEffect target_02005ba4
#define LoadTileResourceAt target_02008fac
#define UpdateSpriteImageMatrix target_0200a90c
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
typedef s32 M2C_UNK;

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
extern M2C_UNK target_021a0af8;
extern M2C_UNK target_021a0b48;
void PlaySoundEffect(void *, s32);
void LoadTileResourceAt(void *, s32, struct Data_LoadTileResourceAt_arg2 *);
void UpdateSpriteImageMatrix(struct Data_SetWidgetSpritePriority_arg0 *);
void SetAnimationIfChanged(struct Data_SetAnimationIfChanged_arg0 *, s32);
void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
void SetTrackTempoAndPitch(void *, void *);
void UpdateScrollOffsetFromWidgetY(void *);

void NineVoltStage_UpdateWonLifeOutro(struct Data_func_ov025_021ed17c_arg0 *arg0, s32 arg1) {
    s32 temp_r4;

    temp_r4 = arg1 >> 0xC;
    UpdateScrollOffsetFromWidgetY(arg0);
    if (temp_r4 >= 6) {
        SetControlVisibility((struct Data_SetControlVisibility_arg0 *) &arg0->padding_411f8[0x26E4], 1);
        UpdateSpriteImageMatrix((struct Data_SetWidgetSpritePriority_arg0 *) &arg0->padding_411f8[0x27AC]);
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

void NineVoltStage_UpdateSpeedUp(struct Data_func_ov025_021ed61c_arg0 *arg0, s32 arg1) {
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
    UpdateSpriteImageMatrix((struct Data_SetWidgetSpritePriority_arg0 *) &arg0->padding_0[0x439A4]);
}

