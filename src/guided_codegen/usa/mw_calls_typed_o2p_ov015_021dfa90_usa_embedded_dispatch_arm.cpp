/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleasePreviewSceneResources ov015_021dfa90_usa_embedded_dispatch
#define ReleaseTileBuffer target_02008dec
#define FreeHeapLocked target_0200274c
#define FreeResourceSlot target_0200c390
#define ReleaseImageBuffer target_01ff8364
#define DestroySceneWidgetResources target_02035ad4
#define ReleaseWidgetBuffers target_0203b2e8
#define LookupModeTableA target_0202d284
#define IsValidArchiveHeader target_0202da58
#define ClearSceneFlagIfAllowed target_0202ed64
#define CopyObjectFrameTiles target_0202fd88
#define CompareGameRecordData target_020308d8
#define IsSceneRecordSlotFree target_02030b08
#define GetMessageString target_0200c3cc
#define GetRuleFrameEntry target_021e1a2c
#define GetBoundedSceneEditorEntry target_021e1a48
#define GetRuleFrameSizeCategory target_021e19c0
#define GetMenuSlotStatePrimary target_0202a4d8
#define RequestSceneMode target_02002298
#define PlaySoundEffect target_02005ba4
#define ResetMenuSoundState target_02005f8c
#define LoadTileResourceAt target_02008fac
#define SetSpriteAnimationIndex target_0200aa2c
#define EnableButtonAndRefresh target_0200e47c
#define SetControlVisibility target_0200ea20
#define SetAnimationCallback target_0200ee5c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define ShowControlWithParams target_02012198
#define ResetScrollState target_02017330
#define SetWidgetByteA6DIfPrimary target_0202a4c8
#define AllocAndLoadSceneBuffer target_0202b26c
#define FreeSaveDataBuffer target_0202b2c0
#define LoadSaveRecordToBuffer target_0202be60
#define CommitSaveWithWorkerSync target_0202c25c
#define CopyObjectFrameTileRegion target_0202cfec
#define MarkRuleFrameSelected target_020307e8
#define CallInitializeScenePromptControls target_0203566c
#define ActivateButtonAndPlaySound target_02037bd4
#define ConfigurePromptActions_02038290 target_02038290
#define SizePromptToText target_020388fc
#define UpdateSceneLayerScroll target_02038cf0
#define UpdateScrollWithSpeedButton target_02038d04
#define IncrementCounter target_02039d4c
#define InitCategorySceneDisplay target_021dee74
#define RefreshCategoryTabVisuals target_021dfb9c
#define InitPromptAnimAndPosition target_021e0a70
#define DrawRuleBackgroundPreview target_021e1088
#define RefreshRuleFrameIcons target_021e13f8
#define RenderRulePreviewLayers target_021e1860
#define UpdateRuleFrameControlVisibility target_021e1954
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

struct Data_ReleaseImageBuffer_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
};
struct Data_RequestSceneMode_arg0 {
    u8 padding_0[112];
    u32 field_70;
    u8 padding_74[45];
    u8 field_a1;
    u8 padding_a2[3];
    u8 field_a5;
};
struct Data_ResetMenuSoundState_arg0 {
    u8 padding_0[872658];
    u8 field_d50d2;
    u8 padding_d50d3[13];
    u32 field_d50e0;
};
struct Data_func_0200604c_arg0_fieldd5030_field0 {
    u8 padding_0[36];
    u32 field_24;
    u32 field_28;
    u32 field_2c;
};
struct Data_func_0200604c_arg0_fieldd5030 {
    struct Data_func_0200604c_arg0_fieldd5030_field0 * field_0;
    u32 field_4;
    u32 field_8;
    u16 field_c;
    u16 field_e;
};
struct Data_func_0200604c_arg0 {
    u8 padding_0[872496];
    struct Data_func_0200604c_arg0_fieldd5030 * field_d5030;
    u8 padding_d5034[158];
    u8 field_d50d2;
};
struct Data_ReleaseTileBuffer_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u16 field_8;
    u16 field_a;
    u16 field_c;
};
struct Data_LoadTileResourceAt_arg2 {
    u8 padding_0[4];
    u32 field_4;
    u16 field_8;
};
struct Data_LoadTileResourceAt_arg0 {
    u8 padding_0[4];
    u32 field_4;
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
struct Data_SetAnimationCallback_arg0 {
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
struct Data_MoveWidgetToAbsolutePositionAlt_arg0 {
    u8 padding_0[20];
    s16 field_14;
    s16 field_16;
    u8 padding_18[12];
    u32 field_24;
    u32 field_28;
    u8 padding_2c[8];
    u16 field_34;
    u8 padding_36[2];
    s16 field_38;
    s16 field_3a;
    u16 field_3c;
    u8 padding_3e[2];
    u8 field_40;
    u8 padding_41[7];
    u32 field_48;
};
struct Data_ShowControlWithParams_arg0 {
    u8 padding_0[12];
    u32 field_c;
    u8 padding_10[16];
    u8 field_20;
    u8 field_21;
    u8 padding_22[170];
    u32 field_cc;
    u32 field_d0;
    u32 field_d4;
    u8 field_d8;
};
struct Data_ResetScrollState_arg0_field1c {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_ResetScrollState_arg0 {
    u8 padding_0[28];
    struct Data_ResetScrollState_arg0_field1c * field_1c;
    u8 padding_20[16];
    u32 field_30;
    u32 field_34;
    u32 field_38;
    u8 padding_3c[12];
    u32 field_48;
    u8 padding_4c[5];
    u8 field_51;
};
struct Data_AllocAndLoadSceneBuffer_arg0 {
    u8 padding_0[143360];
    u32 field_23000;
};
struct Data_FreeSaveDataBuffer_arg0 {
    u8 padding_0[143360];
    u32 field_23000;
};
struct Data_LoadSaveRecordToBuffer_arg1 {
    u16 field_0;
    u16 field_2;
    u32 field_4;
    u8 padding_8[8];
    u32 field_10;
    u32 field_14;
    u8 padding_18[140];
    u8 field_a4;
    u8 padding_a5[91];
    u8 field_100;
    u8 field_101;
    u8 field_102;
    u8 padding_103[3];
    u8 field_106;
};
struct Data_LoadSaveRecordToBuffer_arg0 {
    u8 padding_0[166668];
    u32 field_28b0c;
    u32 field_28b10;
    u32 field_28b14;
    u32 field_28b18;
};
struct Data_CommitSaveWithWorkerSync_arg0 {
    u32 field_0;
    u8 padding_4[12];
    u32 field_10;
    u32 field_14;
    u8 padding_18[166636];
    s32 field_28b04;
    u8 field_28b08;
};
struct Data_IsValidArchiveHeader_arg0 {
    u16 field_0;
    u16 field_2;
};
struct Data_ConfigurePromptActions_02038290_arg0 {
    u8 padding_0[316];
    u16 field_13c;
    u16 field_13e;
    u8 padding_140[4];
    u32 field_144;
    u16 field_148;
    u8 padding_14a[2];
    u32 field_14c;
    u32 field_150;
    u8 padding_154[12];
    u32 field_160;
    u32 field_164;
    u32 field_168;
    u32 field_16c;
    u32 field_170;
    u32 field_174;
    u32 field_178;
    u32 field_17c;
    u32 field_180;
    u32 field_184;
    u32 field_188;
    u32 field_18c;
    u32 field_190;
    s16 field_194;
    u16 field_196;
    u8 padding_198[16];
    u32 field_1a8;
    u8 padding_1ac[16];
    u8 field_1bc;
    u8 field_1bd;
    u8 padding_1be[58];
    u32 field_1f8;
    u32 field_1fc;
    u8 padding_200[884];
    u8 field_574;
    u8 padding_575[367];
    u8 field_6e4;
    u8 padding_6e5[367];
    u8 field_854;
};
struct Data_SizePromptToText_arg0 {
    u8 padding_0[304];
    u16 field_130;
    u16 field_132;
    u16 field_134;
    u16 field_136;
    u16 field_138;
    u16 field_13a;
    u16 field_13c;
    u16 field_13e;
    u32 field_140;
    u32 field_144;
    u16 field_148;
    u8 padding_14a[2];
    u32 field_14c;
    u8 padding_150[64];
    u32 field_190;
    u16 field_194;
    u16 field_196;
    u8 field_198;
};
struct Data_UpdateScrollWithSpeedButton_arg0_field2300 {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_UpdateScrollWithSpeedButton_arg0 {
    u32 field_0;
    u8 padding_4[8928];
    u32 field_22e4;
    u8 padding_22e8[24];
    struct Data_UpdateScrollWithSpeedButton_arg0_field2300 * field_2300;
    u8 padding_2304[16];
    u32 field_2314;
    u32 field_2318;
    u32 field_231c;
    u32 field_2320;
    u32 field_2324;
    u32 field_2328;
    u32 field_232c;
    u8 padding_2330[4];
    u8 field_2334;
    u8 field_2335;
};
struct Data_ReleaseWidgetBuffers_arg0_field0 {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_ReleaseWidgetBuffers_arg0 {
    struct Data_ReleaseWidgetBuffers_arg0_field0 * field_0;
    u8 padding_4[212];
    u32 field_d8;
    u32 field_dc;
};
struct Data_func_ov015_021debd0_arg0_field10 {
    u8 padding_0[116];
    u32 field_74;
};
struct Data_func_ov015_021debd0_arg0_field38 {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_func_ov015_021debd0_arg0_field274 {
    u8 padding_0[56];
    u32 field_38;
};
struct Data_func_ov015_021debd0_arg0_field3e4 {
    u8 padding_0[56];
    u32 field_38;
};
struct Data_func_ov015_021debd0_arg0_field554 {
    u8 padding_0[56];
    u32 field_38;
};
struct Data_func_ov015_021debd0_arg0_field6c4 {
    u8 padding_0[56];
    u32 field_38;
};
struct Data_func_ov015_021debd0_arg0_field834 {
    u8 padding_0[56];
    u32 field_38;
};
struct Data_func_ov015_021debd0_arg0_field9a4 {
    u8 padding_0[56];
    u32 field_38;
};
struct Data_func_ov015_021debd0_arg0_fieldb14 {
    u8 padding_0[56];
    u32 field_38;
};
struct Data_func_ov015_021debd0_arg0_field2300 {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_func_ov015_021debd0_arg0 {
    u8 padding_0[16];
    struct Data_func_ov015_021debd0_arg0_field10 * field_10;
    u8 padding_14[36];
    struct Data_func_ov015_021debd0_arg0_field38 * field_38;
    u8 padding_3c[196];
    u32 * field_100;
    u32 field_104;
    u32 field_108;
    u8 padding_10c[4];
    u32 field_110;
    u32 field_114;
    u32 field_118;
    u32 field_11c;
    u8 padding_120[157];
    u8 field_1bd;
    u8 padding_1be[54];
    u32 field_1f4;
    u8 padding_1f8[124];
    struct Data_func_ov015_021debd0_arg0_field274 * field_274;
    u8 padding_278[352];
    u16 field_3d8;
    u8 padding_3da[10];
    struct Data_func_ov015_021debd0_arg0_field3e4 * field_3e4;
    u8 padding_3e8[352];
    u16 field_548;
    u8 padding_54a[10];
    struct Data_func_ov015_021debd0_arg0_field554 * field_554;
    u8 padding_558[352];
    u16 field_6b8;
    u8 padding_6ba[10];
    struct Data_func_ov015_021debd0_arg0_field6c4 * field_6c4;
    u8 padding_6c8[352];
    u16 field_828;
    u8 padding_82a[10];
    struct Data_func_ov015_021debd0_arg0_field834 * field_834;
    u8 padding_838[364];
    struct Data_func_ov015_021debd0_arg0_field9a4 * field_9a4;
    u8 padding_9a8[352];
    u16 field_b08;
    u8 padding_b0a[10];
    struct Data_func_ov015_021debd0_arg0_fieldb14 * field_b14;
    u8 padding_b18[352];
    u16 field_c78;
    u8 padding_c7a[42];
    u8 field_ca4;
    u8 padding_ca5[59];
    u32 field_ce0;
    u32 field_ce4;
    u8 padding_ce8[5656];
    struct Data_func_ov015_021debd0_arg0_field2300 * field_2300;
    u8 padding_2304[16];
    u32 field_2314;
    u32 field_2318;
    u32 field_231c;
    u8 padding_2320[4];
    u32 field_2324;
    u32 field_2328;
    u32 field_232c;
    u8 padding_2330[4];
    u8 field_2334;
    u8 field_2335;
    u8 padding_2336[2];
    u32 field_2338;
    u8 padding_233c[65932];
    u32 field_124c8;
    u32 field_124cc;
    u32 field_124d0;
    u32 field_124d4;
    u8 padding_124d8[4];
    u32 field_124dc;
    u8 padding_124e0[12];
    u16 field_124ec;
    u8 padding_124ee[58];
    u32 field_12528;
    u8 padding_1252c[4];
    u16 field_12530;
    u8 padding_12532[6];
    u32 field_12538;
    u8 padding_1253c[6];
    u16 field_12542;
    u8 padding_12544[8];
    u32 field_1254c;
    u8 padding_12550[6];
    u16 field_12556;
    u8 padding_12558[8];
    u32 field_12560;
    u8 padding_12564[6];
    u16 field_1256a;
    u8 padding_1256c[48];
    u32 field_1259c;
    u8 padding_125a0[6];
    u16 field_125a6;
    u8 padding_125a8[226];
    s16 field_1268a;
    u16 field_1268c;
    u8 padding_1268e[2];
    u32 field_12690;
    u32 field_12694;
    u32 field_12698;
    u8 padding_1269c[3428];
    u8 field_13400;
    u8 padding_13401[15];
    s16 field_13410;
    u8 padding_13412[2];
    u8 field_13414;
    u8 padding_13415[7];
    u32 field_1341c;
    u8 padding_13420[12];
    u32 field_1342c;
    u8 padding_13430[72];
    u32 field_13478;
    s32 field_1347c;
    u32 field_13480;
    s32 field_13484;
    u32 field_13488;
    s32 field_1348c;
    u8 padding_13490[1544];
    u8 field_13a98;
    u8 padding_13a99[27];
    u32 field_13ab4;
    u8 padding_13ab8[872];
    s16 field_13e20;
    u8 padding_13e22[34];
    u8 field_13e44;
    u8 field_13e45;
    u8 padding_13e46[6298];
    u32 field_156e0;
    u8 padding_156e4[12];
    u32 field_156f0;
    u8 padding_156f4[72];
    s16 field_1573c;
    u8 padding_1573e[78];
    u8 field_1578c;
    u8 field_1578d;
    u8 padding_1578e[950];
    u8 field_15b44;
    u8 field_15b45;
    u8 padding_15b46[950];
    u8 field_15efc;
    u8 field_15efd;
    u8 padding_15efe[54];
    u32 field_15f34;
    u8 padding_15f38[132];
    u32 field_15fbc;
    u32 field_15fc0;
    u8 padding_15fc4[124];
    u16 field_16040;
    u8 padding_16042[54];
    u32 field_16078;
    u8 padding_1607c[17];
    u8 field_1608d;
    u8 padding_1608e[54];
    u32 field_160c4;
    u8 padding_160c8[88];
    u32 field_16120;
    u32 field_16124;
    u8 padding_16128[16];
    u32 field_16138;
    u32 field_1613c;
    u32 field_16140;
    u8 field_16144;
    u8 padding_16145[23];
    s16 field_1615c;
    s16 field_1615e;
    u8 padding_16160[64];
    u32 field_161a0;
    u8 padding_161a4[121];
    u8 field_1621d;
    u8 padding_1621e[4];
    u16 field_16222;
    u8 padding_16224[52];
    u32 field_16258;
    u32 field_1625c;
    u32 field_16260;
    u32 field_16264;
    u8 padding_16268[68];
    u16 field_162ac;
    u16 field_162ae;
    u8 padding_162b0[64];
    u32 field_162f0;
    u8 padding_162f4[308];
    u32 field_16428;
    u32 field_1642c;
    u32 field_16430;
    u32 field_16434;
    u8 padding_16438[60];
    u8 field_16474;
    u8 field_16475;
    u8 padding_16476[54];
    u32 field_164ac;
    u8 padding_164b0[46576];
    u32 field_21aa0;
};
struct Data_func_ov015_021ded20_arg0_field38 {
    u8 padding_0[12];
    u32 field_c;
};
struct Data_func_ov015_021ded20_arg0 {
    u32 field_0;
    u8 padding_4[52];
    struct Data_func_ov015_021ded20_arg0_field38 * field_38;
    u8 padding_3c[8872];
    u32 field_22e4;
    u8 padding_22e8[44];
    u32 field_2314;
    u8 padding_2318[8];
    u32 field_2320;
    u32 field_2324;
    u32 field_2328;
    u8 padding_232c[8];
    u8 field_2334;
    u8 field_2335;
    u8 padding_2336[81174];
    u32 field_1604c;
    u8 padding_16050[47700];
    s32 field_21aa4;
};
struct Data_func_ov015_021dee74_arg0_field38 {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_func_ov015_021dee74_arg0_field19c {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_func_ov015_021dee74_arg0_field274 {
    u8 padding_0[56];
    u32 field_38;
};
struct Data_func_ov015_021dee74_arg0_field3e4 {
    u8 padding_0[56];
    u32 field_38;
};
struct Data_func_ov015_021dee74_arg0_field554 {
    u8 padding_0[56];
    u32 field_38;
};
struct Data_func_ov015_021dee74_arg0_field6c4 {
    u8 padding_0[56];
    u32 field_38;
};
struct Data_func_ov015_021dee74_arg0_field834 {
    u8 padding_0[56];
    u32 field_38;
};
struct Data_func_ov015_021dee74_arg0_field9a4 {
    u8 padding_0[56];
    u32 field_38;
};
struct Data_func_ov015_021dee74_arg0_fieldb14 {
    u8 padding_0[56];
    u32 field_38;
};
struct Data_func_ov015_021dee74_arg0_field2300 {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_func_ov015_021dee74_arg0_field12528 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[4];
    u32 field_c;
    u32 field_10;
};
struct Data_func_ov015_021dee74_arg0_field156e0 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov015_021dee74_arg0_field16454 {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_func_ov015_021dee74_arg0 {
    u8 padding_0[56];
    struct Data_func_ov015_021dee74_arg0_field38 * field_38;
    u8 padding_3c[196];
    u32 * field_100;
    u32 field_104;
    u32 field_108;
    u8 padding_10c[4];
    u32 field_110;
    u32 field_114;
    u32 field_118;
    u32 field_11c;
    u8 padding_120[124];
    struct Data_func_ov015_021dee74_arg0_field19c * field_19c;
    u8 padding_1a0[28];
    u8 field_1bc;
    u8 field_1bd;
    u8 padding_1be[54];
    u32 field_1f4;
    u8 padding_1f8[108];
    u32 * field_264;
    u32 field_268;
    u32 field_26c;
    u8 padding_270[4];
    struct Data_func_ov015_021dee74_arg0_field274 * field_274;
    u8 padding_278[28];
    u8 field_294;
    u8 field_295;
    u8 padding_296[190];
    u32 field_354;
    u32 field_358;
    u8 padding_35c[124];
    u16 field_3d8;
    u8 padding_3da[10];
    struct Data_func_ov015_021dee74_arg0_field3e4 * field_3e4;
    u8 padding_3e8[28];
    u8 field_404;
    u8 field_405;
    u8 padding_406[190];
    u32 field_4c4;
    u32 field_4c8;
    u8 padding_4cc[124];
    u16 field_548;
    u8 padding_54a[10];
    struct Data_func_ov015_021dee74_arg0_field554 * field_554;
    u8 padding_558[28];
    u8 field_574;
    u8 field_575;
    u8 padding_576[190];
    u32 field_634;
    u32 field_638;
    u8 padding_63c[124];
    u16 field_6b8;
    u8 padding_6ba[10];
    struct Data_func_ov015_021dee74_arg0_field6c4 * field_6c4;
    u8 padding_6c8[28];
    u8 field_6e4;
    u8 field_6e5;
    u8 padding_6e6[190];
    u32 field_7a4;
    u32 field_7a8;
    u8 padding_7ac[124];
    u16 field_828;
    u8 padding_82a[10];
    struct Data_func_ov015_021dee74_arg0_field834 * field_834;
    u8 padding_838[28];
    u8 field_854;
    u8 field_855;
    u8 padding_856[190];
    u32 field_914;
    u32 field_918;
    u8 padding_91c[124];
    u16 field_998;
    u8 padding_99a[10];
    struct Data_func_ov015_021dee74_arg0_field9a4 * field_9a4;
    u8 padding_9a8[28];
    u8 field_9c4;
    u8 field_9c5;
    u8 padding_9c6[190];
    u32 field_a84;
    u32 field_a88;
    u8 padding_a8c[124];
    u16 field_b08;
    u8 padding_b0a[10];
    struct Data_func_ov015_021dee74_arg0_fieldb14 * field_b14;
    u8 padding_b18[28];
    u8 field_b34;
    u8 field_b35;
    u8 padding_b36[190];
    u32 field_bf4;
    u32 field_bf8;
    u8 padding_bfc[124];
    u16 field_c78;
    u8 padding_c7a[30];
    u16 field_c98;
    u16 field_c9a;
    u8 padding_c9c[8];
    u8 field_ca4;
    u8 padding_ca5[11];
    u8 field_cb0;
    u8 padding_cb1[47];
    u32 field_ce0;
    u32 field_ce4;
    u8 padding_ce8[5628];
    u32 field_22e4;
    u32 field_22e8;
    u8 padding_22ec[20];
    struct Data_func_ov015_021dee74_arg0_field2300 * field_2300;
    u32 field_2304;
    u32 field_2308;
    u32 field_230c;
    u32 field_2310;
    u32 field_2314;
    u32 field_2318;
    u32 field_231c;
    u8 padding_2320[4];
    u32 field_2324;
    u32 field_2328;
    u32 field_232c;
    u32 field_2330;
    u8 field_2334;
    u8 field_2335;
    u8 padding_2336[2];
    u32 field_2338;
    u8 padding_233c[84];
    u32 field_2390;
    u8 padding_2394[6];
    u16 field_239a;
    u8 padding_239c[300];
    u16 field_24c8;
    u16 field_24ca;
    u32 field_24cc;
    u8 padding_24d0[65528];
    u32 field_124c8;
    u32 field_124cc;
    u32 field_124d0;
    u32 field_124d4;
    u8 padding_124d8[4];
    u32 field_124dc;
    u32 field_124e0;
    u32 field_124e4;
    u32 field_124e8;
    u16 field_124ec;
    u8 padding_124ee[2];
    u32 field_124f0;
    u32 field_124f4;
    u32 field_124f8;
    u32 field_124fc;
    u8 padding_12500[4];
    u32 field_12504;
    u32 field_12508;
    u32 field_1250c;
    u32 field_12510;
    u16 field_12514;
    u8 padding_12516[2];
    u32 field_12518;
    u32 field_1251c;
    u32 field_12520;
    u32 field_12524;
    struct Data_func_ov015_021dee74_arg0_field12528 * field_12528;
    u32 field_1252c;
    u16 field_12530;
    u8 padding_12532[6];
    u32 field_12538;
    u16 field_1253c;
    u16 field_1253e;
    u16 field_12540;
    u16 field_12542;
    u8 padding_12544[8];
    u32 field_1254c;
    u16 field_12550;
    u16 field_12552;
    u16 field_12554;
    u16 field_12556;
    u8 padding_12558[8];
    u32 field_12560;
    u16 field_12564;
    u16 field_12566;
    u16 field_12568;
    u16 field_1256a;
    u8 padding_1256c[48];
    u32 field_1259c;
    u16 field_125a0;
    u16 field_125a2;
    u16 field_125a4;
    u16 field_125a6;
    u8 padding_125a8[216];
    u32 field_12680;
    u8 padding_12684[6];
    s16 field_1268a;
    u16 field_1268c;
    u8 padding_1268e[2];
    u32 field_12690;
    u32 field_12694;
    u32 field_12698;
    u8 padding_1269c[3428];
    u8 field_13400;
    u8 padding_13401[43];
    u32 field_1342c;
    u8 padding_13430[88];
    u32 field_13488;
    u32 field_1348c;
    u8 padding_13490[1536];
    s32 field_13a90;
    u8 padding_13a94[4];
    u8 field_13a98;
    u8 padding_13a99[15];
    s16 field_13aa8;
    u8 padding_13aaa[2];
    u8 field_13aac;
    u8 padding_13aad[3];
    void * field_13ab0;
    u32 field_13ab4;
    u8 padding_13ab8[12];
    u32 field_13ac4;
    u8 padding_13ac8[72];
    u32 field_13b10;
    s32 field_13b14;
    u32 field_13b18;
    s32 field_13b1c;
    u32 field_13b20;
    s32 field_13b24;
    u8 padding_13b28[596];
    u16 field_13d7c;
    u8 padding_13d7e[22];
    u32 field_13d94;
    u32 field_13d98;
    u8 padding_13d9c[48];
    u32 field_13dcc;
    u8 padding_13dd0[72];
    u16 field_13e18;
    u8 padding_13e1a[6];
    s16 field_13e20;
    u8 padding_13e22[34];
    u8 field_13e44;
    u8 field_13e45;
    u8 padding_13e46[6298];
    struct Data_func_ov015_021dee74_arg0_field156e0 * field_156e0;
    u8 padding_156e4[12];
    u32 field_156f0;
    u8 padding_156f4[72];
    s16 field_1573c;
    u8 padding_1573e[78];
    u8 field_1578c;
    u8 field_1578d;
    u8 padding_1578e[546];
    s16 field_159b0;
    u8 padding_159b2[402];
    u8 field_15b44;
    u8 field_15b45;
    u8 padding_15b46[582];
    u8 field_15d8c;
    u8 field_15d8d;
    u8 padding_15d8e[366];
    u8 field_15efc;
    u8 field_15efd;
    u8 padding_15efe[54];
    u32 field_15f34;
    u8 padding_15f38[132];
    u32 field_15fbc;
    u32 field_15fc0;
    u8 padding_15fc4[12];
    u32 field_15fd0;
    u8 padding_15fd4[72];
    s16 field_1601c;
    u8 padding_1601e[34];
    u16 field_16040;
    u8 padding_16042[54];
    u32 field_16078;
    u8 padding_1607c[16];
    u8 field_1608c;
    u8 field_1608d;
    u8 padding_1608e[54];
    u32 field_160c4;
    u8 padding_160c8[88];
    u32 field_16120;
    u32 field_16124;
    u8 padding_16128[16];
    u32 field_16138;
    u32 field_1613c;
    u32 field_16140;
    u8 field_16144;
    u8 padding_16145[11];
    u32 field_16150;
    u8 padding_16154[8];
    s16 field_1615c;
    s16 field_1615e;
    u8 padding_16160[9];
    u8 field_16169;
    u8 padding_1616a[54];
    u32 field_161a0;
    u8 padding_161a4[88];
    u32 field_161fc;
    s32 field_16200;
    u8 padding_16204[12];
    u32 * field_16210;
    u32 field_16214;
    u32 field_16218;
    u8 padding_1621c[1];
    u8 field_1621d;
    u8 field_1621e;
    u8 padding_1621f[3];
    u16 field_16222;
    u8 padding_16224[8];
    u8 field_1622c;
    u8 padding_1622d[7];
    u32 field_16234;
    u8 padding_16238[12];
    u16 field_16244;
    u8 padding_16246[18];
    u32 field_16258;
    u32 field_1625c;
    u32 field_16260;
    u32 field_16264;
    u8 padding_16268[68];
    u16 field_162ac;
    u16 field_162ae;
    u8 padding_162b0[8];
    u8 field_162b8;
    u8 field_162b9;
    u8 padding_162ba[54];
    u32 field_162f0;
    u8 padding_162f4[132];
    u32 field_16378;
    u32 field_1637c;
    u8 padding_16380[12];
    u32 field_1638c;
    u8 padding_16390[72];
    s16 field_163d8;
    u8 padding_163da[34];
    u16 field_163fc;
    u8 padding_163fe[42];
    u32 field_16428;
    u32 field_1642c;
    u32 field_16430;
    u32 field_16434;
    u8 padding_16438[24];
    u32 field_16450;
    struct Data_func_ov015_021dee74_arg0_field16454 * field_16454;
    u8 padding_16458[28];
    u8 field_16474;
    u8 field_16475;
    u8 padding_16476[54];
    u32 field_164ac;
    u8 padding_164b0[124];
    u32 field_1652c;
    u32 field_16530;
    u8 padding_16534[46444];
    u32 field_21aa0;
};
struct Data_func_ov015_021dfa90_arg0_field38 {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_func_ov015_021dfa90_arg0_field19c {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_func_ov015_021dfa90_arg0_fieldedc {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_func_ov015_021dfa90_arg0_field16454 {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_func_ov015_021dfa90_arg0 {
    u8 padding_0[56];
    struct Data_func_ov015_021dfa90_arg0_field38 * field_38;
    u8 padding_3c[212];
    u32 field_110;
    u32 field_114;
    u8 padding_118[132];
    struct Data_func_ov015_021dfa90_arg0_field19c * field_19c;
    u8 padding_1a0[3388];
    struct Data_func_ov015_021dfa90_arg0_fieldedc * field_edc;
    u8 padding_ee0[412];
    u32 field_107c;
    u32 field_1080;
    u8 padding_1084[4796];
    u32 field_2340;
    u32 field_2344;
    u32 field_2348;
    u32 field_234c;
    u8 padding_2350[24];
    u32 field_2368;
    u32 field_236c;
    u32 field_2370;
    u32 field_2374;
    u8 padding_2378[24];
    u32 field_2390;
    u16 field_2394;
    u16 field_2396;
    u16 field_2398;
    u8 padding_239a[65838];
    u32 field_124c8;
    u32 field_124cc;
    u8 padding_124d0[12];
    u32 field_124dc;
    u32 field_124e0;
    u32 field_124e4;
    u32 field_124e8;
    u8 padding_124ec[76];
    u32 field_12538;
    u16 field_1253c;
    u16 field_1253e;
    u16 field_12540;
    u8 padding_12542[10];
    u32 field_1254c;
    u16 field_12550;
    u16 field_12552;
    u16 field_12554;
    u8 padding_12556[10];
    u32 field_12560;
    u16 field_12564;
    u16 field_12566;
    u16 field_12568;
    u8 padding_1256a[50];
    u32 field_1259c;
    u16 field_125a0;
    u16 field_125a2;
    u16 field_125a4;
    u8 padding_125a6[16046];
    struct Data_func_ov015_021dfa90_arg0_field16454 * field_16454;
    u8 padding_16458[212];
    u32 field_1652c;
    u32 field_16530;
};
struct Data_func_ov015_021dfb9c_arg0_field2300 {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_func_ov015_021dfb9c_arg0 {
    u8 padding_0[8960];
    struct Data_func_ov015_021dfb9c_arg0_field2300 * field_2300;
    u8 padding_2304[16];
    u32 field_2314;
    u32 field_2318;
    u32 field_231c;
    u8 padding_2320[4];
    u32 field_2324;
    u8 padding_2328[4];
    u32 field_232c;
    u8 padding_2330[4];
    u8 field_2334;
    u8 field_2335;
    u8 padding_2336[69834];
    u8 field_13400;
    u8 padding_13401[127];
    u32 field_13480;
    u32 field_13484;
    u32 field_13488;
    u32 field_1348c;
    u8 padding_13490[2484];
    u8 field_13e44;
    u8 field_13e45;
    u8 padding_13e46[6470];
    u8 field_1578c;
    u8 field_1578d;
    u8 padding_1578e[1534];
    u8 field_15d8c;
    u8 field_15d8d;
};
struct Data_func_ov015_021dfed8_arg0 {
    u8 padding_0[90232];
    u32 field_16078;
    u8 padding_1607c[16];
    u8 field_1608c;
    u8 field_1608d;
    u8 padding_1608e[146];
    u32 field_16120;
    u32 field_16124;
    u8 padding_16128[16];
    u32 field_16138;
    u32 field_1613c;
    u32 field_16140;
    u8 field_16144;
};
struct Data_func_ov015_021e0024_arg1 {
    u8 padding_0[20];
    s16 field_14;
    s16 field_16;
    u8 padding_18[164];
    u8 field_bc;
};
struct Data_func_ov015_021e0024_arg0_field12528 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[4];
    u32 field_c;
    u32 field_10;
};
struct Data_func_ov015_021e0024_arg0_field156e0 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov015_021e0024_arg0 {
    u8 padding_0[75012];
    u32 field_12504;
    u32 field_12508;
    u32 field_1250c;
    u32 field_12510;
    u16 field_12514;
    u8 padding_12516[2];
    u32 field_12518;
    u32 field_1251c;
    u32 field_12520;
    u32 field_12524;
    struct Data_func_ov015_021e0024_arg0_field12528 * field_12528;
    u32 field_1252c;
    u16 field_12530;
    u8 padding_12532[5478];
    u8 field_13a98;
    u8 padding_13a99[127];
    u32 field_13b18;
    u32 field_13b1c;
    u32 field_13b20;
    u32 field_13b24;
    u8 padding_13b28[6888];
    s16 field_15610;
    s16 field_15612;
    u8 padding_15614[32];
    s16 field_15634;
    s16 field_15636;
    u8 padding_15638[12];
    u32 field_15644;
    u8 padding_15648[152];
    struct Data_func_ov015_021e0024_arg0_field156e0 * field_156e0;
    u8 padding_156e4[12];
    u32 field_156f0;
    u8 padding_156f4[72];
    s16 field_1573c;
    u8 padding_1573e[1614];
    u8 field_15d8c;
    u8 field_15d8d;
    u8 padding_15d8e[48402];
    u32 field_21aa0;
};
struct Data_func_ov015_021e02a4_arg0_field12528 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[4];
    u32 field_c;
    u32 field_10;
};
struct Data_func_ov015_021e02a4_arg0 {
    u8 padding_0[75012];
    u32 field_12504;
    u32 field_12508;
    u32 field_1250c;
    u32 field_12510;
    u16 field_12514;
    u8 padding_12516[2];
    u32 field_12518;
    u32 field_1251c;
    u32 field_12520;
    u32 field_12524;
    struct Data_func_ov015_021e02a4_arg0_field12528 * field_12528;
    u32 field_1252c;
    u16 field_12530;
    u8 padding_12532[14426];
    u8 field_15d8c;
    u8 field_15d8d;
    u8 padding_15d8e[48402];
    u32 field_21aa0;
};
struct Data_func_ov015_021e0330_arg0_field10 {
    u8 padding_0[112];
    u32 field_70;
    u8 padding_74[45];
    u8 field_a1;
    u8 padding_a2[3];
    u8 field_a5;
};
struct Data_func_ov015_021e0330_arg0 {
    u8 padding_0[16];
    struct Data_func_ov015_021e0330_arg0_field10 * field_10;
    u8 padding_14[137868];
    u32 field_21aa0;
};
struct Data_func_ov015_021e0834_arg0 {
    u8 padding_0[304];
    u16 field_130;
    u16 field_132;
    u16 field_134;
    u16 field_136;
    u16 field_138;
    u16 field_13a;
    u16 field_13c;
    u16 field_13e;
    u32 field_140;
    u32 field_144;
    u16 field_148;
    u8 padding_14a[2];
    u32 field_14c;
    u32 field_150;
    u8 padding_154[12];
    u32 field_160;
    u32 field_164;
    u32 field_168;
    u32 field_16c;
    u32 field_170;
    u32 field_174;
    u32 field_178;
    u32 field_17c;
    u32 field_180;
    u32 field_184;
    u32 field_188;
    u32 field_18c;
    u32 field_190;
    s16 field_194;
    u16 field_196;
    u8 field_198;
    u8 padding_199[15];
    u32 field_1a8;
    u8 padding_1ac[76];
    u32 field_1f8;
    u32 field_1fc;
    u8 padding_200[884];
    u8 field_574;
    u8 padding_575[367];
    u8 field_6e4;
    u8 padding_6e5[367];
    u8 field_854;
    u8 padding_855[88099];
    u32 field_16078;
    u8 padding_1607c[164];
    u32 field_16120;
    u32 field_16124;
    u8 padding_16128[16];
    u32 field_16138;
    u32 field_1613c;
    u32 field_16140;
    u8 field_16144;
};
struct Data_func_ov015_021e0a70_arg0 {
    u8 padding_0[90232];
    u32 field_16078;
    u8 padding_1607c[16];
    u8 field_1608c;
    u8 field_1608d;
    u8 padding_1608e[146];
    u32 field_16120;
    u32 field_16124;
    u8 padding_16128[16];
    u32 field_16138;
    u32 field_1613c;
    u32 field_16140;
    u8 field_16144;
};
struct Data_func_ov015_021e0ac8_arg0 {
    u8 padding_0[304];
    u16 field_130;
    u16 field_132;
    u16 field_134;
    u16 field_136;
    u16 field_138;
    u16 field_13a;
    u16 field_13c;
    u16 field_13e;
    u32 field_140;
    u32 field_144;
    u16 field_148;
    u8 padding_14a[2];
    u32 field_14c;
    u32 field_150;
    u8 padding_154[12];
    u32 field_160;
    u32 field_164;
    u32 field_168;
    u32 field_16c;
    u32 field_170;
    u32 field_174;
    u32 field_178;
    u32 field_17c;
    u32 field_180;
    u32 field_184;
    u32 field_188;
    u32 field_18c;
    u32 field_190;
    s16 field_194;
    u16 field_196;
    u8 field_198;
    u8 padding_199[15];
    u32 field_1a8;
    u8 padding_1ac[76];
    u32 field_1f8;
    u32 field_1fc;
    u8 padding_200[884];
    u8 field_574;
    u8 padding_575[367];
    u8 field_6e4;
    u8 padding_6e5[367];
    u8 field_854;
};
struct Data_func_ov015_021e0c9c_arg0 {
    u8 padding_0[90232];
    u32 field_16078;
    u8 padding_1607c[16];
    u8 field_1608c;
    u8 field_1608d;
    u8 padding_1608e[146];
    u32 field_16120;
    u32 field_16124;
    u8 padding_16128[16];
    u32 field_16138;
    u32 field_1613c;
    u32 field_16140;
    u8 field_16144;
};
struct Data_func_ov015_021e1088_arg0_field12528 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[4];
    u32 field_c;
    u32 field_10;
    u16 field_14;
};
struct Data_func_ov015_021e1088_arg0 {
    u8 padding_0[75012];
    u32 field_12504;
    u32 field_12508;
    u32 field_1250c;
    u32 field_12510;
    u16 field_12514;
    u8 padding_12516[2];
    s32 field_12518;
    s32 field_1251c;
    s32 field_12520;
    s32 field_12524;
    struct Data_func_ov015_021e1088_arg0_field12528 * field_12528;
    u32 field_1252c;
    u16 field_12530;
    u8 padding_12532[62830];
    u32 field_21aa0;
};
struct Data_func_ov015_021e13f8_arg0 {
    u8 padding_0[137888];
    u32 field_21aa0;
};
struct Data_func_ov015_021e1954_arg0 {
    u8 padding_0[89484];
    u8 field_15d8c;
    u8 field_15d8d;
};
struct Data_func_ov015_021e19c0_arg0 {
    u8 padding_0[137888];
    u32 field_21aa0;
};
struct Data_func_ov015_021e1a2c_result {
    s32 field_0;
    u32 field_4;
    u32 field_8;
    s16 field_c;
    s16 field_e;
    s16 field_10;
    s16 field_12;
    s16 field_14;
    s16 field_16;
};
struct Data_func_ov015_021e1a2c_arg0 {
    u8 padding_0[137888];
    u32 field_21aa0;
};
struct Data_func_ov015_021e1a48_result {
    s32 field_0;
    u32 field_4;
    u32 field_8;
    s16 field_c;
    s16 field_e;
    s16 field_10;
    s16 field_12;
};
struct Data_func_ov015_021e1a48_arg0 {
    u8 padding_0[137888];
    u32 field_21aa0;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021e3040;
extern s16 target_020c0b5c;
extern s16 target_021a2b78;
extern s32 *target_021cb850;
extern s32 target_020c0b68;
extern s32 target_020c0b6c;
extern s32 target_021a0ad0;
extern s32 target_021a2b8c;
extern s32 target_021a2bb4;
extern s32 target_021a2bbc;
extern s32 target_021a2bc0;
extern s32 target_021a2bc4;
extern s32 target_021a2bcc;
extern s32 target_021a2c30;
extern s32 target_021a2c84;
extern s32 target_021a2c94;
extern s32 target_021cb86c;
extern s8 target_021a2b63;
extern struct Data_func_0200604c_arg0 target_020ca010;
extern struct Data_FreeSaveDataBuffer_arg0 target_021a2d24;
extern struct Data_IsValidArchiveHeader_arg0 target_021b5d24;
extern u32 target_021a2760;
extern u32 target_021a2c88;
extern u32 target_021a2c8c;
extern u8 *target_021c5d24;
extern "C" s32 LookupModeTableA(s32, s32);
extern "C" s32 IsValidArchiveHeader(struct Data_IsValidArchiveHeader_arg0 *);
extern "C" s32 ClearSceneFlagIfAllowed(M2C_UNK *, s32);
extern "C" s32 CopyObjectFrameTiles(void *, s32, s32, s32, s32);
extern "C" s32 CompareGameRecordData(u8 *, u8 *);
extern "C" s32 IsSceneRecordSlotFree(void *, s32);
extern "C" struct Data_GetMessageString_result * GetMessageString(M2C_UNK *, s32);
extern "C" struct Data_func_ov015_021e1a2c_result * GetRuleFrameEntry(struct Data_func_ov015_021e1a2c_arg0 *, s32);
extern "C" struct Data_func_ov015_021e1a48_result * GetBoundedSceneEditorEntry(struct Data_func_ov015_021e1a48_arg0 *);
extern "C" u32 GetRuleFrameSizeCategory(struct Data_func_ov015_021e19c0_arg0 *, s32);
extern "C" u8 GetMenuSlotStatePrimary(M2C_UNK *, s32, s32);
extern "C" void ReleaseImageBuffer(struct Data_ReleaseImageBuffer_arg0 *);
extern "C" void RequestSceneMode(struct Data_RequestSceneMode_arg0 *, s32);
extern "C" void FreeHeapLocked(void);
extern "C" void PlaySoundEffect(void *, s32);
extern "C" void ResetMenuSoundState(struct Data_ResetMenuSoundState_arg0 *, s32);
extern "C" void ReleaseTileBuffer(struct Data_ReleaseTileBuffer_arg0 *);
extern "C" void LoadTileResourceAt(struct Data_LoadTileResourceAt_arg0 *, s32, struct Data_LoadTileResourceAt_arg2 *);
extern "C" void SetSpriteAnimationIndex(struct Data_SetSpriteAnimationIndex_arg0 *, s16);
extern "C" void FreeResourceSlot(M2C_UNK *, s32);
extern "C" void EnableButtonAndRefresh(struct Data_EnableButtonAndRefresh_arg0 *);
extern "C" void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
extern "C" void SetAnimationCallback(struct Data_SetAnimationCallback_arg0 *, s32, s32, s32);
extern "C" void MoveWidgetToAbsolutePositionAlt(struct Data_MoveWidgetToAbsolutePositionAlt_arg0 *, s16, s32, u16, u8);
extern "C" void ShowControlWithParams(struct Data_ShowControlWithParams_arg0 *, s32, s32, s32, u8);
extern "C" void ResetScrollState(struct Data_ResetScrollState_arg0 *);
extern "C" void SetWidgetByteA6DIfPrimary(M2C_UNK *, s32, s32, s8);
extern "C" void AllocAndLoadSceneBuffer(struct Data_AllocAndLoadSceneBuffer_arg0 *, void *, s32);
extern "C" void FreeSaveDataBuffer(struct Data_FreeSaveDataBuffer_arg0 *);
extern "C" void LoadSaveRecordToBuffer(struct Data_LoadSaveRecordToBuffer_arg0 *, struct Data_LoadSaveRecordToBuffer_arg1 *, s32, u32, s32);
extern "C" void CommitSaveWithWorkerSync(struct Data_CommitSaveWithWorkerSync_arg0 *);
extern "C" void CopyObjectFrameTileRegion(M2C_UNK *, s32, s32, s32, s32, s32, s32, s32);
extern "C" void MarkRuleFrameSelected(void *, s32);
extern "C" void CallInitializeScenePromptControls(void);
extern "C" void DestroySceneWidgetResources(void);
extern "C" void ActivateButtonAndPlaySound(void *, u32 *, u8, s32, s32);
extern "C" void ConfigurePromptActions_02038290(struct Data_ConfigurePromptActions_02038290_arg0 *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern "C" void SizePromptToText(struct Data_SizePromptToText_arg0 *, void *, s32, s32, u8, s16, s16, s32);
extern "C" void UpdateSceneLayerScroll(void);
extern "C" void UpdateScrollWithSpeedButton(struct Data_UpdateScrollWithSpeedButton_arg0 *);
extern "C" void IncrementCounter(void *, s32);
extern "C" void ReleaseWidgetBuffers(struct Data_ReleaseWidgetBuffers_arg0 *);
extern "C" void InitCategorySceneDisplay(struct Data_func_ov015_021dee74_arg0 *);
extern "C" void RefreshCategoryTabVisuals(struct Data_func_ov015_021dfb9c_arg0 *);
extern "C" void InitPromptAnimAndPosition(struct Data_func_ov015_021e0a70_arg0 *);
extern "C" void DrawRuleBackgroundPreview(struct Data_func_ov015_021e1088_arg0 *);
extern "C" void RefreshRuleFrameIcons(struct Data_func_ov015_021e13f8_arg0 *);
extern "C" void RenderRulePreviewLayers(void);
extern "C" void UpdateRuleFrameControlVisibility(struct Data_func_ov015_021e1954_arg0 *);


struct CallTable9 { virtual int method0(); virtual int method1(); virtual int method2(); virtual int method3(); virtual int method4(); virtual int method5(); virtual int method6(); virtual int method7(); virtual int method8(); virtual int method9(); };
extern "C" void ReleasePreviewSceneResources(struct Data_func_ov015_021dfa90_arg0 *arg0) {
    s32 var_r7;

    DestroySceneWidgetResources();
    ReleaseImageBuffer((struct Data_ReleaseImageBuffer_arg0 *) (&arg0->padding_3c[0x9C] + 0x12400));
    ReleaseTileBuffer((struct Data_ReleaseTileBuffer_arg0 *) (&arg0->padding_118[0x1C] + 0x12400));
    ReleaseTileBuffer((struct Data_ReleaseTileBuffer_arg0 *) (&arg0->padding_118[0x30] + 0x12400));
    ReleaseTileBuffer((struct Data_ReleaseTileBuffer_arg0 *) (&arg0->padding_118[0x44] + 0x12400));
    var_r7 = 0;
    do {
        ReleaseTileBuffer((struct Data_ReleaseTileBuffer_arg0 *) ((var_r7 * 0x14) + (s32) (&arg0->padding_1a0[0x3D0] + 0x12000)));
        var_r7 += 1;
    } while (var_r7 < 2);
    ReleaseTileBuffer((struct Data_ReleaseTileBuffer_arg0 *) (&arg0->padding_118[0x80] + 0x12400));
    ((CallTable9 *)((u8 *)arg0 + 0x38))->method9();
    if (arg0->field_124c8 != 0) {
        FreeHeapLocked();
        arg0->field_124c8 = 0;
    }
    if (arg0->field_124cc != 0) {
        FreeHeapLocked();
        arg0->field_124cc = 0;
    }
    ReleaseWidgetBuffers((struct Data_ReleaseWidgetBuffers_arg0 *) (&arg0->padding_3c[0x18] + 0x16400));
    FreeResourceSlot((s32 *) &target_021a2760, 0x34);
    FreeResourceSlot((s32 *) &target_021a2760, 0x35);
}