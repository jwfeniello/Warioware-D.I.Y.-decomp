/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FreeSceneBuffers ov001_021df56c_usa_embedded_dispatch
#define ReleaseTileBuffer target_02008dec
#define FreeHeapLocked target_0200274c
#define FreeResourceSlot target_0200c390
#define ReleaseImageBuffer target_01ff8364
#define FreeSceneResources_021e0f54 target_021e0f54
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadPaletteFile_02007a6c target_02007a6c
#define SceneDestructor_021de6d8 target_021de6d8
#define DeletingSceneDestructor_021de844 target_021de844
#define CopyTilesWithDefault target_01ff87cc
#define LoadTwoResources target_0200136c
#define ResetMenuSoundState target_02005f8c
#define LoadCharacterGraphicsFile target_020088e0
#define LoadTileResourceAt target_02008fac
#define LoadScreenTilemap target_02009380
#define SetSpriteAnimationIndex target_0200aa2c
#define SetAnimationCallback target_0200ee5c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetEntryAnimation target_02011960
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
#define ConfigurePromptActions_02038290 target_02038290
#define DrawBackgroundMessage target_021dfd54
#define DisplayMenuDateAndTime target_021e014c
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
struct Data_CopyTilesWithDefault_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u32 field_8;
};
struct Data_func_02003b50_arg0 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u32 field_1c;
    u32 field_20;
    u32 field_24;
    u32 field_28;
    u32 field_2c;
    u32 field_30;
    u32 field_34;
    u32 field_38;
    u32 field_3c;
    u32 field_40;
    u32 field_44;
    u32 field_48;
    u32 field_4c;
    u32 field_50;
    u32 field_54;
    u32 field_58;
    u32 field_5c;
    u32 field_60;
    u32 field_64;
    u32 field_68;
    u32 field_6c;
    u32 field_70;
    u32 field_74;
    u32 field_78;
    u32 field_7c;
    u32 field_80;
    u32 field_84;
    u32 field_88;
    u32 field_8c;
    u32 field_90;
    u32 field_94;
    u32 field_98;
    u32 field_9c;
    u32 field_a0;
    u32 field_a4;
    u32 field_a8;
    u32 field_ac;
    u32 field_b0;
    u32 field_b4;
    u32 field_b8;
    u32 field_bc;
    u32 field_c0;
    u32 field_c4;
    u32 field_c8;
    u32 field_cc;
    u32 field_d0;
    u32 field_d4;
    u32 field_d8;
    u32 field_dc;
    u32 field_e0;
    u32 field_e4;
    u32 field_e8;
    u32 field_ec;
    u32 field_f0;
    u32 field_f4;
    u8 field_f8;
    u8 padding_f9[3];
    u32 field_fc;
    u8 field_100;
    u8 padding_101[3];
    u32 field_104;
    u8 field_108;
    u8 padding_109[3];
    u32 field_10c;
    u8 field_110;
    u8 padding_111[3];
    u32 field_114;
    u32 field_118;
    u32 field_11c;
    u32 field_120;
    u32 field_124;
    u32 field_128;
    u32 field_12c;
    u32 field_130;
    u32 field_134;
    u32 field_138;
    u32 field_13c;
    u32 field_140;
    u32 field_144;
    u32 field_148;
    u32 field_14c;
    u32 field_150;
    u32 field_154;
    u32 field_158;
    u32 field_15c;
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
    u32 field_194;
    u32 field_198;
    u32 field_19c;
    u32 field_1a0;
    u32 field_1a4;
    u32 field_1a8;
    u32 field_1ac;
    u32 field_1b0;
    u32 field_1b4;
    u32 field_1b8;
    u32 field_1bc;
    u32 field_1c0;
    u32 field_1c4;
    u32 field_1c8;
    u32 field_1cc;
    u32 field_1d0;
    u8 padding_1d4[8];
    u32 field_1dc;
    u32 field_1e0;
    u32 field_1e4;
    u32 field_1e8;
    u32 field_1ec;
    u32 field_1f0;
    u32 field_1f4;
    u32 field_1f8;
    u32 field_1fc;
    u32 field_200;
    u32 field_204;
    u32 field_208;
    u32 field_20c;
    u32 field_210;
    u32 field_214;
    u32 field_218;
    u32 field_21c;
    u8 field_220;
    u8 padding_221[3];
    u32 field_224;
    u8 field_228;
    u8 padding_229[3];
    u32 field_22c;
    u8 field_230;
    u8 padding_231[3];
    u32 field_234;
    u8 field_238;
    u8 padding_239[3];
    u32 field_23c;
    u32 field_240;
    u32 field_244;
    u32 field_248;
    u32 field_24c;
    u32 field_250;
    u32 field_254;
    u8 field_258;
    u8 field_259;
    u8 padding_25a[2];
    u32 field_25c;
    u32 field_260;
    u32 field_264;
};
struct Data_ResetMenuSoundState_arg0 {
    u8 padding_0[872658];
    u8 field_d50d2;
    u8 padding_d50d3[13];
    u32 field_d50e0;
};
struct Data_LoadPaletteFile_02007a6c_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u16 field_8;
};
struct Data_func_02008ddc_arg0 {
    u8 padding_0[14];
    u16 field_e;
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
struct Data_LoadScreenTilemap_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u16 field_8;
    u16 field_a;
    u16 field_c;
    u16 field_e;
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
struct Data_func_ov001_021de6d8_arg0_field38 {
    u8 padding_0[36];
    u32 field_24;
    u8 padding_28[32];
    u32 field_48;
};
struct Data_func_ov001_021de6d8_arg0_field19c {
    u8 padding_0[36];
    u32 field_24;
    u8 padding_28[32];
    u32 field_48;
};
struct Data_func_ov001_021de6d8_arg0_field263c {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_func_ov001_021de6d8_arg0_field36e4 {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_func_ov001_021de6d8_arg0_field3a9c {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_func_ov001_021de6d8_arg0_field3e54 {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_func_ov001_021de6d8_arg0_field4178 {
    u8 padding_0[36];
    u32 field_24;
    u8 padding_28[32];
    u32 field_48;
};
struct Data_func_ov001_021de6d8_arg0 {
    u32 field_0;
    u8 padding_4[52];
    struct Data_func_ov001_021de6d8_arg0_field38 * field_38;
    u8 padding_3c[212];
    u32 field_110;
    u32 field_114;
    u8 padding_118[132];
    struct Data_func_ov001_021de6d8_arg0_field19c * field_19c;
    u8 padding_1a0[3388];
    u32 field_edc;
    u8 padding_ee0[5212];
    u32 field_233c;
    u32 field_2340;
    u8 padding_2344[32];
    u32 field_2364;
    u32 field_2368;
    u8 padding_236c[32];
    u32 field_238c;
    u32 field_2390;
    u8 padding_2394[308];
    u32 field_24c8;
    u32 field_24cc;
    u8 padding_24d0[308];
    u32 field_2604;
    u32 field_2608;
    u16 field_260c;
    u16 field_260e;
    u16 field_2610;
    u8 padding_2612[6];
    u32 field_2618;
    u32 field_261c;
    u16 field_2620;
    u16 field_2622;
    u16 field_2624;
    u8 padding_2626[6];
    u32 * field_262c;
    u8 padding_2630[4];
    u32 * field_2634;
    u8 padding_2638[4];
    struct Data_func_ov001_021de6d8_arg0_field263c * field_263c;
    u8 padding_2640[196];
    u32 field_2704;
    u32 field_2708;
    u8 padding_270c[4056];
    struct Data_func_ov001_021de6d8_arg0_field36e4 * field_36e4;
    u8 padding_36e8[196];
    u32 field_37ac;
    u32 field_37b0;
    u8 padding_37b4[744];
    struct Data_func_ov001_021de6d8_arg0_field3a9c * field_3a9c;
    u8 padding_3aa0[196];
    u32 field_3b64;
    u32 field_3b68;
    u8 padding_3b6c[744];
    struct Data_func_ov001_021de6d8_arg0_field3e54 * field_3e54;
    u8 padding_3e58[196];
    u32 field_3f1c;
    u32 field_3f20;
    u8 padding_3f24[444];
    u32 field_40e0;
    u32 field_40e4;
    u8 padding_40e8[116];
    u32 * field_415c;
    u8 padding_4160[24];
    struct Data_func_ov001_021de6d8_arg0_field4178 * field_4178;
    u8 padding_417c[228];
    u32 field_4260;
    u32 field_4264;
    u8 padding_4268[536];
    u32 field_4480;
    u8 padding_4484[32];
    u32 field_44a4;
};
struct Data_func_ov001_021de844_arg0_field38 {
    u8 padding_0[36];
    u32 field_24;
    u8 padding_28[32];
    u32 field_48;
};
struct Data_func_ov001_021de844_arg0_field19c {
    u8 padding_0[36];
    u32 field_24;
    u8 padding_28[32];
    u32 field_48;
};
struct Data_func_ov001_021de844_arg0_field263c {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_func_ov001_021de844_arg0_field36e4 {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_func_ov001_021de844_arg0_field3a9c {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_func_ov001_021de844_arg0_field3e54 {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_func_ov001_021de844_arg0_field4178 {
    u8 padding_0[36];
    u32 field_24;
    u8 padding_28[32];
    u32 field_48;
};
struct Data_func_ov001_021de844_arg0 {
    u32 field_0;
    u8 padding_4[52];
    struct Data_func_ov001_021de844_arg0_field38 * field_38;
    u8 padding_3c[212];
    u32 field_110;
    u32 field_114;
    u8 padding_118[132];
    struct Data_func_ov001_021de844_arg0_field19c * field_19c;
    u8 padding_1a0[3388];
    u32 field_edc;
    u8 padding_ee0[5212];
    u32 field_233c;
    u32 field_2340;
    u8 padding_2344[32];
    u32 field_2364;
    u32 field_2368;
    u8 padding_236c[32];
    u32 field_238c;
    u32 field_2390;
    u8 padding_2394[308];
    u32 field_24c8;
    u32 field_24cc;
    u8 padding_24d0[308];
    u32 field_2604;
    u32 field_2608;
    u16 field_260c;
    u16 field_260e;
    u16 field_2610;
    u8 padding_2612[6];
    u32 field_2618;
    u32 field_261c;
    u16 field_2620;
    u16 field_2622;
    u16 field_2624;
    u8 padding_2626[6];
    u32 * field_262c;
    u8 padding_2630[4];
    u32 * field_2634;
    u8 padding_2638[4];
    struct Data_func_ov001_021de844_arg0_field263c * field_263c;
    u8 padding_2640[196];
    u32 field_2704;
    u32 field_2708;
    u8 padding_270c[4056];
    struct Data_func_ov001_021de844_arg0_field36e4 * field_36e4;
    u8 padding_36e8[196];
    u32 field_37ac;
    u32 field_37b0;
    u8 padding_37b4[744];
    struct Data_func_ov001_021de844_arg0_field3a9c * field_3a9c;
    u8 padding_3aa0[196];
    u32 field_3b64;
    u32 field_3b68;
    u8 padding_3b6c[744];
    struct Data_func_ov001_021de844_arg0_field3e54 * field_3e54;
    u8 padding_3e58[196];
    u32 field_3f1c;
    u32 field_3f20;
    u8 padding_3f24[444];
    u32 field_40e0;
    u32 field_40e4;
    u8 padding_40e8[116];
    u32 * field_415c;
    u8 padding_4160[24];
    struct Data_func_ov001_021de844_arg0_field4178 * field_4178;
    u8 padding_417c[228];
    u32 field_4260;
    u32 field_4264;
    u8 padding_4268[536];
    u32 field_4480;
    u8 padding_4484[32];
    u32 field_44a4;
};
struct Data_func_ov001_021dea00_arg0_field38 {
    u8 padding_0[12];
    u32 field_c;
};
struct Data_func_ov001_021dea00_arg0 {
    u32 field_0;
    u8 padding_4[52];
    struct Data_func_ov001_021dea00_arg0_field38 * field_38;
    u8 padding_3c[16132];
    s16 field_3f40;
    u8 padding_3f42[34];
    s16 field_3f64;
};
struct Data_func_ov001_021df56c_arg0_field38 {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_func_ov001_021df56c_arg0 {
    u8 padding_0[56];
    struct Data_func_ov001_021df56c_arg0_field38 * field_38;
    u8 padding_3c[9356];
    u32 field_24c8;
    u32 field_24cc;
    u8 padding_24d0[312];
    u32 field_2608;
    u16 field_260c;
    u16 field_260e;
    u16 field_2610;
    u8 padding_2612[10];
    u32 field_261c;
    u16 field_2620;
    u16 field_2622;
    u16 field_2624;
};
struct Data_func_ov001_021df634_arg1 {
    u32 field_0;
    u8 padding_4[16];
    s16 field_14;
    s16 field_16;
    u8 padding_18[68];
    u32 field_5c;
    u32 field_60;
    u8 padding_64[88];
    u8 field_bc;
};
struct Data_func_ov001_021df634_arg0 {
    u8 padding_0[13688];
    u32 field_3578;
    u8 padding_357c[12];
    s16 field_3588;
    s16 field_358a;
    u8 padding_358c[32];
    s16 field_35ac;
    s16 field_35ae;
    u8 padding_35b0[12];
    u32 field_35bc;
    u8 padding_35c0[152];
    u32 field_3658;
    u8 padding_365c[12];
    u32 field_3668;
    u8 padding_366c[72];
    s16 field_36b4;
    u8 padding_36b6[44];
    s16 field_36e2;
    u8 padding_36e4[2164];
    u8 field_3f58;
    u8 padding_3f59[127];
    u32 field_3fd8;
    u32 field_3fdc;
    u32 field_3fe0;
    u32 field_3fe4;
    u8 padding_3fe8[1180];
    u8 field_4484;
    u8 padding_4485[3];
    u32 field_4488;
    u8 padding_448c[12];
    u32 field_4498;
    u32 field_449c;
    u32 field_44a0;
};
struct Data_func_ov001_021df96c_arg0 {
    u8 padding_0[16552];
    u32 field_40a8;
    u8 padding_40ac[16];
    u8 field_40bc;
    u8 field_40bd;
    u8 padding_40be[146];
    u32 field_4150;
    u32 field_4154;
    u8 padding_4158[16];
    u32 field_4168;
    u32 field_416c;
    u32 field_4170;
    u8 field_4174;
};
struct Data_func_ov001_021dfa00_arg0 {
    u8 padding_0[16216];
    u8 field_3f58;
    u8 padding_3f59[127];
    u32 field_3fd8;
    u32 field_3fdc;
    u32 field_3fe0;
    u32 field_3fe4;
    u8 padding_3fe8[1180];
    u8 field_4484;
    u8 padding_4485[3];
    u32 field_4488;
    u8 padding_448c[12];
    u32 field_4498;
    u32 field_449c;
    u32 field_44a0;
};
struct Data_func_ov001_021dfa00_arg1 {
    u8 padding_0[92];
    u32 field_5c;
    u32 field_60;
};
struct Data_func_ov001_021dfce8_arg0_field4010 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov001_021dfce8_arg0 {
    u8 padding_0[16216];
    u8 field_3f58;
    u8 padding_3f59[127];
    u32 field_3fd8;
    u32 field_3fdc;
    u32 field_3fe0;
    u32 field_3fe4;
    u8 padding_3fe8[40];
    struct Data_func_ov001_021dfce8_arg0_field4010 * field_4010;
    u8 padding_4014[12];
    u32 field_4020;
    u8 padding_4024[72];
    s16 field_406c;
    u8 padding_406e[1066];
    u32 field_4498;
};
struct Data_func_ov001_021e0028_arg0 {
    u8 padding_0[16552];
    u32 field_40a8;
    u8 padding_40ac[16];
    u8 field_40bc;
    u8 field_40bd;
    u8 padding_40be[146];
    u32 field_4150;
    u32 field_4154;
    u8 padding_4158[16];
    u32 field_4168;
    u32 field_416c;
    u32 field_4170;
    u8 field_4174;
};
struct Data_func_ov001_021e0080_arg0 {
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
struct Data_func_ov001_021e014c_arg0 {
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
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_021e035c;
extern M2C_UNK target_021e0580;
extern M2C_UNK target_021e0650;
extern M2C_UNK target_021e0664;
extern M2C_UNK target_021e0678;
extern s32 target_021a2b88;
extern struct Data_func_02003b50_arg0 target_020c94f4;
extern struct Data_ResetMenuSoundState_arg0 target_020ca010;
extern struct Data_func_02008ddc_arg0 target_021a0b34;
extern struct Data_LoadScreenTilemap_arg0 target_021a0b48;
extern u32 target_021a2760;
extern u8 FreeSceneResources_021e0f54;
extern "C" s32 GetSpriteShapeSizeIndex(s32);
extern "C" u32 LoadPaletteFile_02007a6c(struct Data_LoadPaletteFile_02007a6c_arg0 *, M2C_UNK *, s32, s32, u32);
extern "C" void * SceneDestructor_021de6d8(struct Data_func_ov001_021de6d8_arg0 *);
extern "C" void * DeletingSceneDestructor_021de844(struct Data_func_ov001_021de844_arg0 *);
extern "C" void ReleaseImageBuffer(struct Data_ReleaseImageBuffer_arg0 *);
extern "C" void CopyTilesWithDefault(struct Data_CopyTilesWithDefault_arg0 *, s32, s32);
extern "C" void LoadTwoResources(u8 *);
extern "C" void FreeHeapLocked(void);
extern "C" void ResetMenuSoundState(struct Data_ResetMenuSoundState_arg0 *, s32);
extern "C" void LoadCharacterGraphicsFile(s32, M2C_UNK *, s32, s32);
extern "C" void ReleaseTileBuffer(struct Data_ReleaseTileBuffer_arg0 *);
extern "C" void LoadTileResourceAt(struct Data_LoadTileResourceAt_arg0 *, s32, struct Data_LoadTileResourceAt_arg2 *);
extern "C" void LoadScreenTilemap(struct Data_LoadScreenTilemap_arg0 *, M2C_UNK *, s32, s32);
extern "C" void SetSpriteAnimationIndex(struct Data_SetSpriteAnimationIndex_arg0 *, s16);
extern "C" void FreeResourceSlot(M2C_UNK *, s32);
extern "C" void SetAnimationCallback(struct Data_SetAnimationCallback_arg0 *, s32, s32, s32);
extern "C" void MoveWidgetToAbsolutePositionAlt(struct Data_MoveWidgetToAbsolutePositionAlt_arg0 *, s16, s32, u16, u8);
extern "C" void SetEntryAnimation(struct Data_SetEntryAnimation_arg0 *, s32, s32);
extern "C" void ShowControlWithParams(struct Data_ShowControlWithParams_arg0 *, s32, s32, s32, u8);
extern "C" void ActivateButtonAndPlaySound(void *, u32 *, u8, s32, s32);
extern "C" void ConfigurePromptActions_02038290(struct Data_ConfigurePromptActions_02038290_arg0 *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern "C" void DrawBackgroundMessage(void);
extern "C" void DisplayMenuDateAndTime(struct Data_func_ov001_021e014c_arg0 *);


struct CallTable9 { virtual int method0(); virtual int method1(); virtual int method2(); virtual int method3(); virtual int method4(); virtual int method5(); virtual int method6(); virtual int method7(); virtual int method8(); virtual int method9(); };
extern "C" void FreeSceneBuffers(struct Data_func_ov001_021df56c_arg0 *arg0) {
    s32 var_r4;

    ((CallTable9 *)((u8 *)arg0 + 0x38))->method9();
    ReleaseTileBuffer((struct Data_ReleaseTileBuffer_arg0 *) (&arg0->padding_3c[0x1C8] + 0x2400));
    var_r4 = 0;
    do {
        ReleaseImageBuffer((struct Data_ReleaseImageBuffer_arg0 *) ((var_r4 * 0x28) + (s32) (&arg0->padding_3c[0x9C] + 0x2400)));
        ReleaseTileBuffer((struct Data_ReleaseTileBuffer_arg0 *) ((var_r4 * 0x14) + (s32) (&arg0->padding_3c[0x564] + 0x2000)));
        var_r4 += 1;
    } while (var_r4 < 5);
    ReleaseTileBuffer((struct Data_ReleaseTileBuffer_arg0 *) (&arg0->padding_3c[0x1DC] + 0x2400));
    if (arg0->field_24c8 != 0) {
        FreeHeapLocked();
        arg0->field_24c8 = 0;
    }
    if (arg0->field_24cc != 0) {
        FreeHeapLocked();
        arg0->field_24cc = 0;
    }
    FreeResourceSlot((s32 *) &target_021a2760, 1);
    FreeResourceSlot((s32 *) &target_021a2760, 2);
}