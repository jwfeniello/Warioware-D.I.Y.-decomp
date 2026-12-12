/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ToggleTransferModeWithTransition ov005_021fd1e0_usa_call_args
#define NormalizeTransferMode target_0220247c
#define ActivateButtonAndPlaySound target_02037bd4
#define ToggleTransferPanelLayout target_021fd248
#define ClearSaveRecordIfEnabled target_0202878c
#define IsValidArchiveHeader target_0202da58
#define IsEntryFlagSet target_020400d8
#define IsTransferReceiveModeActive target_021ea9f4
#define IsTransferSendModeActive target_021fa288
#define HandleTransferPromptChoiceState target_021fe940
#define CheckTransferChoiceResult target_021fea1c
#define IsTransferChannelIdle target_021ff5a0
#define SetTransferChannelByte target_0220137c
#define GetMessageString target_0200c3cc
#define PlaySoundEffectAlt target_02005bb0
#define SetWidgetSpritePriority target_0200a90c
#define SetSpriteAnimationIndex target_0200aa2c
#define SetAnimationTotalDuration target_0200ac00
#define EnableButtonAndRefresh target_0200e47c
#define SetControlVisibility target_0200ea20
#define SetAnimationActive target_0200ee2c
#define SetEntryAnimation target_02011960
#define RequestChannelClose_0201dd94 target_0201dd94
#define SetTransferChoiceFlags target_0201de60
#define RequestChannelTransition target_0201def8
#define GetScenePromptConfig target_0203a2dc
#define DrawMenuEntryBarChart target_02041490
#define LayoutMenuPanelByMode target_02041bbc
#define StartWidgetFadeOutAnimation target_02042694
#define SetField2AC target_02042c20
#define StartTransferPromptAction target_021fc26c
#define SetTransferDialogText target_021fc71c
#define ShowTransferChoiceWidgets_021fd478 target_021fd478
#define UpdateTransferChannelInfo target_021ff8f0
#define ResetTransferPromptState target_021ff934
#define ResetTransferPromptFields target_021fff00
#define SetTransferSlotEnabled target_0220185c
#define UpdateTransferChoiceWidgets target_02201a5c
#define RefreshTransferPanelEntrySprites target_02201b00
#define SetTransferPromptEnabled target_02201bec
#define QueueOrPlaySoundEffect target_02201d50
#define SetTransferSelectionPreview target_02201e48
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

struct Data_SetWidgetSpritePriority_arg0 {
    u8 padding_0[12];
    s32 field_c;
    s32 field_10;
    u16 field_14;
    u8 padding_16[102];
    u32 field_7c;
    u32 field_80;
    u32 field_84;
    u32 field_88;
    u32 field_8c;
    u32 field_90;
    u32 field_94;
    u32 field_98;
};
struct Data_SetSpriteAnimationIndex_arg0_field1c {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_SetSpriteAnimationIndex_arg0_field24 {
    u8 padding_0[4];
    u16 field_4;
};
struct Data_SetSpriteAnimationIndex_arg0_field3c {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_SetSpriteAnimationIndex_arg0_field54_fieldc {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_SetSpriteAnimationIndex_arg0_field54 {
    u8 padding_0[12];
    struct Data_SetSpriteAnimationIndex_arg0_field54_fieldc * field_c;
};
struct Data_SetSpriteAnimationIndex_arg0 {
    u8 padding_0[28];
    struct Data_SetSpriteAnimationIndex_arg0_field1c * field_1c;
    u8 padding_20[4];
    struct Data_SetSpriteAnimationIndex_arg0_field24 * field_24;
    u8 padding_28[4];
    u32 field_2c;
    u8 padding_30[12];
    struct Data_SetSpriteAnimationIndex_arg0_field3c * field_3c;
    u8 padding_40[16];
    u32 field_50;
    struct Data_SetSpriteAnimationIndex_arg0_field54 * field_54;
    u32 field_58;
    u8 padding_5c[28];
    s16 field_78;
};
struct Data_SetAnimationTotalDuration_arg0_field1c {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_SetAnimationTotalDuration_arg0_field20 {
    u8 padding_0[4];
    u16 field_4;
};
struct Data_SetAnimationTotalDuration_arg0_field24 {
    u8 padding_0[4];
    u16 field_4;
};
struct Data_SetAnimationTotalDuration_arg0_field3c {
    u16 field_0;
    u16 field_2;
    u32 field_4;
    u8 padding_8[4];
    u32 field_c;
};
struct Data_SetAnimationTotalDuration_arg0_field54_fieldc {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_SetAnimationTotalDuration_arg0_field54 {
    u8 padding_0[12];
    struct Data_SetAnimationTotalDuration_arg0_field54_fieldc * field_c;
};
struct Data_SetAnimationTotalDuration_arg0 {
    u8 padding_0[28];
    struct Data_SetAnimationTotalDuration_arg0_field1c * field_1c;
    struct Data_SetAnimationTotalDuration_arg0_field20 * field_20;
    struct Data_SetAnimationTotalDuration_arg0_field24 * field_24;
    u32 field_28;
    u32 field_2c;
    s32 field_30;
    s32 field_34;
    u8 padding_38[4];
    struct Data_SetAnimationTotalDuration_arg0_field3c * field_3c;
    u32 field_40;
    u32 field_44;
    u32 field_48;
    u16 field_4c;
    u8 padding_4e[2];
    u32 field_50;
    struct Data_SetAnimationTotalDuration_arg0_field54 * field_54;
    u32 field_58;
    u8 padding_5c[28];
    u16 field_78;
};
struct Data_GetMessageString_result {
    u8 padding_0[1];
    s8 field_1;
    s8 field_2;
};
struct Data_EnableButtonAndRefresh_arg0 {
    u8 padding_0[36];
    u32 field_24;
    u8 padding_28[4];
    u8 field_2c;
    u8 padding_2d[15];
    s16 field_3c;
    u8 padding_3e[2];
    u8 field_40;
    u8 padding_41[3];
    void * field_44;
    u32 field_48;
    u8 padding_4c[12];
    u32 field_58;
    u8 padding_5c[72];
    u32 field_a4;
    s32 field_a8;
    u32 field_ac;
    s32 field_b0;
    u32 field_b4;
    s32 field_b8;
};
struct Data_SetControlVisibility_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_SetAnimationActive_arg0 {
    u8 padding_0[36];
    s32 field_24;
    u8 padding_28[4];
    u8 field_2c;
    u8 padding_2d[23];
    void * field_44;
    u32 field_48;
    u8 padding_4c[12];
    u32 field_58;
    u8 padding_5c[80];
    u32 field_ac;
    s32 field_b0;
    u32 field_b4;
    s32 field_b8;
};
struct Data_SetEntryAnimation_arg0_fielde4 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_SetEntryAnimation_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[220];
    struct Data_SetEntryAnimation_arg0_fielde4 * field_e4;
    u8 padding_e8[12];
    u32 field_f4;
    u8 padding_f8[72];
    s16 field_140;
    u8 padding_142[44];
    s16 field_16e;
};
struct Data_func_0201dc78_arg0 {
    u8 padding_0[9164];
    u32 field_23cc;
};
struct Data_RequestChannelClose_0201dd94_arg0 {
    u8 padding_0[9080];
    u32 field_2378;
    u8 padding_237c[67];
    u8 field_23bf;
    u8 padding_23c0[3];
    u8 field_23c3;
    u8 padding_23c4[1];
    u8 field_23c5;
    u8 padding_23c6[6];
    u32 field_23cc;
};
struct Data_SetTransferChoiceFlags_arg0 {
    u8 padding_0[6753];
    u8 field_1a61;
    u8 field_1a62;
};
struct Data_RequestChannelTransition_arg0 {
    u8 padding_0[9076];
    u16 field_2374;
    u8 padding_2376[2];
    u32 field_2378;
    u8 padding_237c[67];
    u8 field_23bf;
    u8 padding_23c0[4];
    u8 field_23c4;
    u8 padding_23c5[1];
    u8 field_23c6;
    u8 padding_23c7[5];
    u32 field_23cc;
};
struct Data_ClearSaveRecordIfEnabled_arg1 {
    u8 padding_0[165];
    u8 field_a5;
    u8 field_a6;
    u8 padding_a7[57];
    u16 field_e0;
    u8 padding_e2[2];
    u32 field_e4;
};
struct Data_ClearSaveRecordIfEnabled_arg0 {
    u8 padding_0[80];
    u32 field_50;
    u16 field_54;
};
struct Data_IsValidArchiveHeader_arg0 {
    u16 field_0;
    u16 field_2;
};
struct Data_GetScenePromptConfig_arg0 {
    u8 padding_0[12];
    u32 field_c;
    u8 padding_10[352];
    u32 field_170;
    u8 padding_174[4];
    u32 field_178;
    u8 padding_17c[12];
    u8 field_188;
};
struct Data_DrawMenuEntryBarChart_arg0_field220 {
    u8 padding_0[20];
    u16 field_14;
    u16 field_16;
};
struct Data_DrawMenuEntryBarChart_arg0_field294 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[24];
    u8 field_20;
    u8 field_21;
    u8 padding_22[332];
    s16 field_16e;
};
struct Data_DrawMenuEntryBarChart_arg0_field298 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[24];
    u8 field_20;
    u8 field_21;
    u8 padding_22[332];
    s16 field_16e;
};
struct Data_DrawMenuEntryBarChart_arg0_field29c {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[24];
    u8 field_20;
    u8 field_21;
    u8 padding_22[332];
    s16 field_16e;
};
struct Data_DrawMenuEntryBarChart_arg0_field2a0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[24];
    u8 field_20;
    u8 field_21;
    u8 padding_22[332];
    s16 field_16e;
};
struct Data_DrawMenuEntryBarChart_arg0_field2a4 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[24];
    u8 field_20;
    u8 field_21;
    u8 padding_22[332];
    s16 field_16e;
};
struct Data_DrawMenuEntryBarChart_arg0_field2a8 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[24];
    u8 field_20;
    u8 field_21;
    u8 padding_22[332];
    s16 field_16e;
};
struct Data_DrawMenuEntryBarChart_arg0_field2ac {
    u8 padding_0[20];
    u16 field_14;
    u16 field_16;
    u8 padding_18[8];
    u8 field_20;
    u8 field_21;
    u8 padding_22[38];
    u32 field_48;
    u8 padding_4c[112];
    u8 field_bc;
};
struct Data_DrawMenuEntryBarChart_arg0 {
    u8 padding_0[20];
    u16 field_14;
    u16 field_16;
    u8 padding_18[192];
    u32 field_d8;
    u8 padding_dc[4];
    u32 field_e0;
    u8 padding_e4[88];
    u32 field_13c;
    u32 field_140;
    u8 padding_144[32];
    u32 field_164;
    u32 field_168;
    u8 padding_16c[90];
    u8 field_1c6;
    u8 padding_1c7[1];
    u32 field_1c8;
    u32 field_1cc;
    u8 padding_1d0[80];
    struct Data_DrawMenuEntryBarChart_arg0_field220 * field_220;
    u32 field_224;
    u32 field_228;
    u32 field_22c;
    u32 field_230;
    u8 padding_234[96];
    struct Data_DrawMenuEntryBarChart_arg0_field294 * field_294;
    struct Data_DrawMenuEntryBarChart_arg0_field298 * field_298;
    struct Data_DrawMenuEntryBarChart_arg0_field29c * field_29c;
    struct Data_DrawMenuEntryBarChart_arg0_field2a0 * field_2a0;
    struct Data_DrawMenuEntryBarChart_arg0_field2a4 * field_2a4;
    struct Data_DrawMenuEntryBarChart_arg0_field2a8 * field_2a8;
    struct Data_DrawMenuEntryBarChart_arg0_field2ac * field_2ac;
};
struct Data_DrawMenuEntryBarChart_arg1 {
    u8 padding_0[172];
    u16 field_ac;
};
struct Data_LayoutMenuPanelByMode_arg0_field220 {
    u8 padding_0[20];
    u16 field_14;
    u16 field_16;
};
struct Data_LayoutMenuPanelByMode_arg0_field224 {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_LayoutMenuPanelByMode_arg0_field228 {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_LayoutMenuPanelByMode_arg0_field22c {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_LayoutMenuPanelByMode_arg0_field230 {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_LayoutMenuPanelByMode_arg0_field2ac {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_LayoutMenuPanelByMode_arg0 {
    u8 padding_0[20];
    u16 field_14;
    u16 field_16;
    u8 padding_18[192];
    u32 field_d8;
    u8 padding_dc[4];
    u32 field_e0;
    u8 padding_e4[225];
    u8 field_1c5;
    u8 field_1c6;
    u8 padding_1c7[1];
    u32 field_1c8;
    u8 padding_1cc[4];
    u8 field_1d0;
    u8 field_1d1;
    u8 field_1d2;
    u8 field_1d3;
    u8 padding_1d4[76];
    struct Data_LayoutMenuPanelByMode_arg0_field220 * field_220;
    struct Data_LayoutMenuPanelByMode_arg0_field224 * field_224;
    struct Data_LayoutMenuPanelByMode_arg0_field228 * field_228;
    struct Data_LayoutMenuPanelByMode_arg0_field22c * field_22c;
    struct Data_LayoutMenuPanelByMode_arg0_field230 * field_230;
    u8 padding_234[120];
    struct Data_LayoutMenuPanelByMode_arg0_field2ac * field_2ac;
};
struct Data_StartWidgetFadeOutAnimation_arg0 {
    u8 padding_0[36];
    u32 field_24;
    u32 field_28;
    u8 padding_2c[8];
    u16 field_34;
    u8 padding_36[2];
    u16 field_38;
    u16 field_3a;
    u16 field_3c;
    u8 padding_3e[2];
    u8 field_40;
    u8 padding_41[7];
    u32 field_48;
    u8 padding_4c[16];
    u32 field_5c;
    u32 field_60;
    u8 padding_64[80];
    u32 field_b4;
    u32 field_b8;
};
struct Data_SetField2AC_arg0 {
    u8 padding_0[684];
    u32 field_2ac;
};
struct Data_func_ov005_021ea9f4_arg0 {
    u8 padding_0[9700];
    u32 field_25e4;
    u8 padding_25e8[4];
    u32 field_25ec;
    u8 padding_25f0[5];
    u8 field_25f5;
};
struct Data_func_ov005_021fa288_arg0 {
    u8 padding_0[9700];
    u32 field_25e4;
    u8 padding_25e8[4];
    u32 field_25ec;
    u8 padding_25f0[4];
    u8 field_25f4;
};
struct Data_func_ov005_021fc26c_arg0 {
    u8 padding_0[148];
    u32 field_94;
    u32 field_98;
    u8 padding_9c[9368];
    u32 field_2534;
    u8 padding_2538[22];
    u8 field_254e;
    u8 padding_254f[57];
    u32 field_2588;
    u32 field_258c;
};
struct Data_func_ov005_021fc584_arg0 {
    u8 padding_0[9608];
    u32 field_2588;
    u32 field_258c;
    u8 padding_2590[72];
    u32 field_25d8;
    u8 padding_25dc[8];
    u32 field_25e4;
    u8 padding_25e8[4];
    u32 field_25ec;
    u8 padding_25f0[5];
    u8 field_25f5;
};
struct Data_func_ov005_021fc71c_arg0_field2438 {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_func_ov005_021fc71c_arg0 {
    u8 padding_0[9272];
    struct Data_func_ov005_021fc71c_arg0_field2438 * field_2438;
    u8 padding_243c[16];
    u32 field_244c;
    u32 field_2450;
    u8 padding_2454[76];
    u32 field_24a0;
    u8 padding_24a4[4];
    u32 field_24a8;
    u8 field_24ac;
    u8 padding_24ad[1];
    u8 field_24ae;
    u8 padding_24af[1];
    u16 field_24b0;
    u16 field_24b2;
    u8 field_24b4;
    u8 padding_24b5[158039];
    u32 field_28e0c;
};
struct Data_func_ov005_021fc8ec_result {
    u8 padding_0[20];
    u16 field_14;
    u16 field_16;
};
struct Data_func_ov005_021fce78_arg0 {
    u8 padding_0[9551];
    u8 field_254f;
    u8 padding_2550[57156];
    u8 field_10494;
    u8 padding_10495[99115];
    u8 field_287c0;
    u8 padding_287c1[171];
    u32 field_2886c;
};
struct Data_func_ov005_021fcf48_arg0_field22bd4 {
    u8 padding_0[80];
    u32 field_50;
    u16 field_54;
};
struct Data_func_ov005_021fcf48_arg0 {
    u8 padding_0[9643];
    u8 field_25ab;
    u8 field_25ac;
    u8 padding_25ad[49];
    u8 field_25de;
    u8 padding_25df[5];
    u32 field_25e4;
    u8 padding_25e8[4];
    u32 field_25ec;
    u8 padding_25f0[4];
    u8 field_25f4;
    u8 field_25f5;
    u8 padding_25f6[132494];
    s32 field_22b84;
    u8 padding_22b88[76];
    struct Data_func_ov005_021fcf48_arg0_field22bd4 * field_22bd4;
};
struct Data_func_ov005_021fd1e0_arg0_field22e88 {
    u8 padding_0[22];
    u16 field_16;
    u8 padding_18[164];
    u8 field_bc;
};
struct Data_func_ov005_021fd1e0_arg0 {
    u8 padding_0[9556];
    u32 field_2554;
    u8 padding_2558[83];
    u8 field_25ab;
    u8 padding_25ac[32];
    u32 field_25cc;
    u8 padding_25d0[39];
    u8 field_25f7;
    u8 padding_25f8[132492];
    u32 field_22b84;
    u8 padding_22b88[76];
    u32 field_22bd4;
    u8 padding_22bd8[96];
    u32 field_22c38;
    u32 field_22c3c;
    u8 padding_22c40[80];
    u32 field_22c90;
    u32 field_22c94;
    u8 padding_22c98[168];
    u32 field_22d40;
    u32 field_22d44;
    u8 padding_22d48[96];
    u32 field_22da8;
    u8 padding_22dac[220];
    struct Data_func_ov005_021fd1e0_arg0_field22e88 * field_22e88;
    u8 padding_22e8c[4];
    u32 field_22e90;
    u32 field_22e94;
    u8 padding_22e98[24441];
    u8 field_28e11;
    u8 padding_28e12[26];
    u32 field_28e2c;
    u8 padding_28e30[12];
    u32 field_28e3c;
};
struct Data_func_ov005_021fd248_arg0_field22e88 {
    u8 padding_0[20];
    u16 field_14;
    u16 field_16;
    u8 padding_18[8];
    u8 field_20;
    u8 field_21;
    u8 padding_22[154];
    u8 field_bc;
};
struct Data_func_ov005_021fd248_arg0 {
    u8 padding_0[9556];
    u32 field_2554;
    u8 padding_2558[83];
    u8 field_25ab;
    u8 padding_25ac[75];
    u8 field_25f7;
    u8 padding_25f8[132492];
    u32 field_22b84;
    u8 padding_22b88[76];
    u32 field_22bd4;
    u8 padding_22bd8[24];
    u16 field_22bf0;
    u16 field_22bf2;
    u8 padding_22bf4[8];
    u8 field_22bfc;
    u8 field_22bfd;
    u8 padding_22bfe[22];
    s16 field_22c14;
    u8 padding_22c16[2];
    s16 field_22c18;
    u8 padding_22c1a[2];
    u8 field_22c1c;
    u8 padding_22c1d[7];
    u32 field_22c24;
    u8 padding_22c28[12];
    u32 field_22c34;
    u32 field_22c38;
    u32 field_22c3c;
    u8 padding_22c40[64];
    u32 field_22c80;
    s32 field_22c84;
    u32 field_22c88;
    s32 field_22c8c;
    u32 field_22c90;
    s32 field_22c94;
    u8 padding_22c98[28];
    u32 field_22cb4;
    u8 padding_22cb8[4];
    u32 field_22cbc;
    u8 padding_22cc0[88];
    u32 field_22d18;
    u32 field_22d1c;
    u8 padding_22d20[32];
    u32 field_22d40;
    u32 field_22d44;
    u8 padding_22d48[89];
    u8 field_22da1;
    u8 field_22da2;
    u8 padding_22da3[1];
    u32 field_22da4;
    u32 field_22da8;
    u8 field_22dac;
    u8 field_22dad;
    u8 field_22dae;
    u8 field_22daf;
    u8 padding_22db0[76];
    u32 field_22dfc;
    u32 field_22e00;
    u32 field_22e04;
    u32 field_22e08;
    u32 field_22e0c;
    u8 padding_22e10[96];
    u32 field_22e70;
    u32 field_22e74;
    u32 field_22e78;
    u32 field_22e7c;
    u32 field_22e80;
    u32 field_22e84;
    struct Data_func_ov005_021fd248_arg0_field22e88 * field_22e88;
    u8 padding_22e8c[4];
    u32 field_22e90;
    u32 field_22e94;
    u8 padding_22e98[24440];
    u8 field_28e10;
    u8 field_28e11;
    u8 field_28e12;
    u8 padding_28e13[13];
    u32 field_28e20;
    u8 padding_28e24[8];
    u32 field_28e2c;
    u8 padding_28e30[12];
    u32 field_28e3c;
};
struct Data_func_ov005_021fd478_arg0_field2438 {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_func_ov005_021fd478_arg0 {
    u8 padding_0[148];
    u32 field_94;
    u32 field_98;
    u8 padding_9c[9116];
    struct Data_func_ov005_021fd478_arg0_field2438 * field_2438;
    u8 padding_243c[100];
    u32 field_24a0;
    u8 padding_24a4[4];
    u32 field_24a8;
    u8 field_24ac;
    u8 padding_24ad[1];
    u8 field_24ae;
    u8 padding_24af[1];
    u16 field_24b0;
    u16 field_24b2;
    u8 field_24b4;
    u8 padding_24b5[127];
    u32 field_2534;
    u8 padding_2538[22];
    u8 field_254e;
    u8 field_254f;
    u8 padding_2550[12];
    u32 field_255c;
    u8 padding_2560[40];
    u32 field_2588;
    u32 field_258c;
    u8 padding_2590[17];
    u8 field_25a1;
    u8 padding_25a2[84];
    u8 field_25f6;
    u8 padding_25f7[529];
    u8 field_2808;
    u8 padding_2809[157187];
    u32 field_28e0c;
    u8 padding_28e10[56];
    u32 field_28e48;
    u8 padding_28e4c[53];
    u8 field_28e81;
    u8 field_28e82;
    u8 padding_28e83[1];
    u32 field_28e84;
    u32 field_28e88;
    u8 field_28e8c;
    u8 field_28e8d;
};
struct Data_func_ov005_021fdb5c_arg0_field28e7c {
    u8 padding_0[1];
    u8 field_1;
};
struct Data_func_ov005_021fdb5c_arg0 {
    u8 padding_0[9524];
    u32 field_2534;
    u8 padding_2538[36];
    u32 field_255c;
    u8 padding_2560[40];
    u32 field_2588;
    u32 field_258c;
    u8 padding_2590[17];
    u8 field_25a1;
    u8 padding_25a2[84];
    u8 field_25f6;
    u8 padding_25f7[529];
    u8 field_2808;
    u8 padding_2809[157187];
    u32 field_28e0c;
    u8 padding_28e10[56];
    u32 field_28e48;
    u8 padding_28e4c[48];
    struct Data_func_ov005_021fdb5c_arg0_field28e7c * field_28e7c;
    u8 padding_28e80[1];
    u8 field_28e81;
    u8 field_28e82;
    u8 padding_28e83[1];
    u32 field_28e84;
    u32 field_28e88;
    u8 field_28e8c;
    u8 field_28e8d;
};
struct Data_func_ov005_021fdc7c_arg0_field39fb0 {
    u8 padding_0[18];
    u8 field_12;
};
struct Data_func_ov005_021fdc7c_arg0 {
    u8 padding_0[344];
    u32 field_158;
    u32 field_15c;
    u8 padding_160[2516];
    u8 field_b34;
    u8 padding_b35[6655];
    s32 field_2534;
    u8 padding_2538[80];
    u32 field_2588;
    u32 field_258c;
    u8 padding_2590[157932];
    u32 field_28e7c;
    u8 padding_28e80[69936];
    struct Data_func_ov005_021fdc7c_arg0_field39fb0 * field_39fb0;
};
struct Data_func_ov005_021fe168_arg0_field28e7c {
    u8 padding_0[232];
    u32 field_e8;
    u8 padding_ec[32];
    u32 field_10c;
    u32 field_110;
};
struct Data_func_ov005_021fe168_arg0 {
    u8 padding_0[344];
    u32 field_158;
    u32 field_15c;
    u8 padding_160[9256];
    u32 field_2588;
    u32 field_258c;
    u8 padding_2590[157932];
    struct Data_func_ov005_021fe168_arg0_field28e7c * field_28e7c;
};
struct Data_func_ov005_021fe940_arg0 {
    u8 padding_0[167548];
    u32 field_28e7c;
};
struct Data_func_ov005_021fea1c_arg0_field28e7c_fielde4 {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_func_ov005_021fea1c_arg0_field28e7c {
    u8 padding_0[228];
    struct Data_func_ov005_021fea1c_arg0_field28e7c_fielde4 * field_e4;
    u32 field_e8;
    u32 field_ec;
    u32 field_f0;
    u8 padding_f4[4];
    u32 field_f8;
    u32 field_fc;
    u8 padding_100[4];
    u8 field_104;
    u8 field_105;
    u8 padding_106[2];
    u32 field_108;
    u32 field_10c;
    u32 field_110;
    u8 padding_114[8];
    u32 field_11c;
    u32 field_120;
};
struct Data_func_ov005_021fea1c_arg0 {
    u8 padding_0[344];
    u32 field_158;
    u32 field_15c;
    u8 padding_160[9256];
    u32 field_2588;
    u32 field_258c;
    u8 padding_2590[157932];
    struct Data_func_ov005_021fea1c_arg0_field28e7c * field_28e7c;
};
struct Data_func_ov005_021ff8f0_arg0 {
    u8 padding_0[167548];
    u32 field_28e7c;
};
struct Data_func_ov005_021ff934_arg0_field28e7c {
    u8 padding_0[1];
    u8 field_1;
};
struct Data_func_ov005_021ff934_arg0 {
    u8 padding_0[167548];
    struct Data_func_ov005_021ff934_arg0_field28e7c * field_28e7c;
    u8 padding_28e80[12];
    u8 field_28e8c;
};
struct Data_func_ov005_021fff00_arg0 {
    u8 padding_0[167553];
    u8 field_28e81;
    u8 field_28e82;
    u8 padding_28e83[1];
    u32 field_28e84;
    u32 field_28e88;
    u8 field_28e8c;
    u8 field_28e8d;
};
struct Data_func_ov005_0220137c_arg0_field39fb0 {
    u8 padding_0[18];
    u8 field_12;
};
struct Data_func_ov005_0220137c_arg0 {
    u8 padding_0[237488];
    struct Data_func_ov005_0220137c_arg0_field39fb0 * field_39fb0;
};
struct Data_func_ov005_02201a5c_arg0 {
    u8 padding_0[9551];
    u8 field_254f;
    u8 padding_2550[156272];
    u8 field_287c0;
    u8 padding_287c1[171];
    u32 field_2886c;
};
struct Data_func_ov005_02201b00_arg0 {
    u8 padding_0[9551];
    u8 field_254f;
    u8 padding_2550[12];
    u32 field_255c;
    u8 padding_2560[156256];
    u8 field_287c0;
    u8 padding_287c1[171];
    u32 field_2886c;
};
struct Data_func_ov005_02201b00_arg1 {
    u32 field_0;
    u8 padding_4[16];
    s16 field_14;
    s16 field_16;
};
struct Data_func_ov005_02201bec_arg0 {
    u8 padding_0[9718];
    u8 field_25f6;
    u8 padding_25f7[529];
    u8 field_2808;
};
struct Data_func_ov005_02201e48_arg0 {
    u8 padding_0[9556];
    u32 field_2554;
    u8 padding_2558[132772];
    u8 field_22bfc;
    u8 field_22bfd;
    u8 padding_22bfe[2];
    u32 field_22c00;
    u8 padding_22c04[4];
    u8 field_22c08;
    u8 padding_22c09[11];
    s16 field_22c14;
    u8 padding_22c16[2];
    s16 field_22c18;
    u8 padding_22c1a[2];
    u8 field_22c1c;
    u8 padding_22c1d[3];
    void * field_22c20;
    u32 field_22c24;
    u8 padding_22c28[12];
    u32 field_22c34;
    u32 field_22c38;
    u32 field_22c3c;
    u8 padding_22c40[64];
    u32 field_22c80;
    s32 field_22c84;
    u32 field_22c88;
    s32 field_22c8c;
    u32 field_22c90;
    s32 field_22c94;
    u8 padding_22c98[504];
    u32 field_22e90;
    u32 field_22e94;
    u8 padding_22e98[24440];
    u8 field_28e10;
    u8 field_28e11;
    u8 field_28e12;
    u8 padding_28e13[13];
    u32 field_28e20;
    u8 padding_28e24[8];
    u32 field_28e2c;
    u8 padding_28e30[12];
    u32 field_28e3c;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_022038e0;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_02205588;
extern M2C_UNK target_022055f8;
extern s32 target_021a2760;
extern struct Data_func_0201dc78_arg0 *target_021a2b34;
extern struct Data_IsValidArchiveHeader_arg0 target_021a5d24;
s32 ClearSaveRecordIfEnabled(struct Data_ClearSaveRecordIfEnabled_arg0 *, struct Data_ClearSaveRecordIfEnabled_arg1 *, s32);
s32 IsValidArchiveHeader(struct Data_IsValidArchiveHeader_arg0 *);
s32 IsEntryFlagSet(s32, s32);
s32 IsTransferReceiveModeActive(struct Data_func_ov005_021ea9f4_arg0 *);
s32 IsTransferSendModeActive(struct Data_func_ov005_021fa288_arg0 *);
s32 HandleTransferPromptChoiceState(struct Data_func_ov005_021fe940_arg0 *, s32, s32, s32);
s32 CheckTransferChoiceResult(struct Data_func_ov005_021fea1c_arg0 *, s32, s32, s32);
s32 IsTransferChannelIdle(void *);
s32 SetTransferChannelByte(struct Data_func_ov005_0220137c_arg0 *);
s32 NormalizeTransferMode(s32);
struct Data_GetMessageString_result * GetMessageString(M2C_UNK *, s32);
void PlaySoundEffectAlt(void *, s32);
void SetWidgetSpritePriority(struct Data_SetWidgetSpritePriority_arg0 *);
void SetSpriteAnimationIndex(struct Data_SetSpriteAnimationIndex_arg0 *, s16);
void SetAnimationTotalDuration(struct Data_SetAnimationTotalDuration_arg0 *);
void EnableButtonAndRefresh(struct Data_EnableButtonAndRefresh_arg0 *);
void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
void SetAnimationActive(struct Data_SetAnimationActive_arg0 *, s32);
void SetEntryAnimation(struct Data_SetEntryAnimation_arg0 *, s32, s32);
void RequestChannelClose_0201dd94(struct Data_RequestChannelClose_0201dd94_arg0 *);
void SetTransferChoiceFlags(struct Data_SetTransferChoiceFlags_arg0 *);
void RequestChannelTransition(struct Data_RequestChannelTransition_arg0 *);
void ActivateButtonAndPlaySound(void *, u32 *, u8, s32, s32);
void GetScenePromptConfig(struct Data_GetScenePromptConfig_arg0 *, u32);
void DrawMenuEntryBarChart(struct Data_DrawMenuEntryBarChart_arg0 *, struct Data_DrawMenuEntryBarChart_arg1 *, M2C_UNK *, s32);
void LayoutMenuPanelByMode(struct Data_LayoutMenuPanelByMode_arg0 *, u32);
void StartWidgetFadeOutAnimation(struct Data_StartWidgetFadeOutAnimation_arg0 *);
void SetField2AC(struct Data_SetField2AC_arg0 *, void *);
void StartTransferPromptAction(struct Data_func_ov005_021fc26c_arg0 *, s32, s32);
void SetTransferDialogText(struct Data_func_ov005_021fc71c_arg0 *, s8 *, s32);
void ToggleTransferPanelLayout(struct Data_func_ov005_021fd248_arg0 *, int);
void ShowTransferChoiceWidgets_021fd478(struct Data_func_ov005_021fd478_arg0 *);
void UpdateTransferChannelInfo(struct Data_func_ov005_021ff8f0_arg0 *);
void ResetTransferPromptState(struct Data_func_ov005_021ff934_arg0 *);
void ResetTransferPromptFields(struct Data_func_ov005_021fff00_arg0 *);
void SetTransferSlotEnabled(void *, s32, s32, s32);
void UpdateTransferChoiceWidgets(struct Data_func_ov005_02201a5c_arg0 *, u32 *, s32, s32);
void RefreshTransferPanelEntrySprites(struct Data_func_ov005_02201b00_arg0 *, struct Data_func_ov005_02201b00_arg1 *, s32, s32);
void SetTransferPromptEnabled(struct Data_func_ov005_02201bec_arg0 *, s32, s8);
void QueueOrPlaySoundEffect(void *, s32, s32, s8);
void SetTransferSelectionPreview(struct Data_func_ov005_02201e48_arg0 *, s32, s32, u32);

void ToggleTransferModeWithTransition(struct Data_func_ov005_021fd1e0_arg0 *arg0, u32 *arg1) {
    s32 outgoing_0;
    s32 var_r3;
    u8 var_r1;

    if (arg0->field_25f7 != 0) {
        var_r3 = 3;
    } else {
        var_r3 = 1;
    }
    outgoing_0 = 0;
    ActivateButtonAndPlaySound(arg0, arg1, 0U, var_r3, outgoing_0);
    if (arg0->field_25f7 == 0) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    arg0->field_25f7 = var_r1;
    NormalizeTransferMode((s32) arg0->field_25cc);
    ToggleTransferPanelLayout((struct Data_func_ov005_021fd248_arg0 *) arg0, 0);
}
