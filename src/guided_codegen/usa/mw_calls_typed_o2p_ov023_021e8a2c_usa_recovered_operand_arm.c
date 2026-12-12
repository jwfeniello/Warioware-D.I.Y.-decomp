/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitMicrogameSceneDisplay_021e8a2c ov023_021e8a2c_usa_recovered_operand
#define FreeHeapLocked target_0200274c_a1
#define LoadScreenTilemap target_02009380_a4
#define RegisterPaletteFromData target_0200b2f4_a3
#define RegisterTextureFromData target_0200b3cc_a3
#define LoadCanvasCharFileWithFormat target_01ff8540_a4
#define LoadTwoResources target_0200136c_a1
#define CheckFileExistsWhenIdle target_0200604c_a2
#define LoadAndRegisterPaletteFile target_0200b288_a3
#define LoadAndRegisterTextureFile target_0200b360_a3
#define ReadTransferDateField target_021efdc0
#define InitCanvasSurface target_01ff82f0_a3
#define FillBufferRange target_01ff8398_a2
#define CopyTilesWithDefault target_01ff87cc_a3
#define FillTilemapRange target_02008e20_a2
#define NextMicrogameRandomValue target_01ff8024_a1
#define DestroySoundHandle target_02005b70_a1
#define GetSpriteShapeSizeIndex target_02007eb0_a1
#define LinearInterpolate target_0200c4b8_a5
#define InterpolateQuadratic target_0200c4e8_a5
#define StartInterpolationReversed target_0200c558_a5
#define DestructWidget_02012898 target_02012898
#define DestructMicrogameRuntimeSceneBase target_021deef0
#define SetSceneTrackPitch target_021e41c4
#define SetTrackTempoAndPitch target_021e42ec
#define LoadPaletteFromBuffer target_02007b0c_a3
#define _s32_div_f target_020b3f68_a2
#define RuntimeU32Div target_020b4174_a2
#define GetInputStateByte810 target_020059d8_a1
#define BeginTransferPromptTransition target_021ee264
#define InitializeSceneSpritePositions target_021ee330
#define DestructImageBuffer target_01ff81fc
#define DestructImageBufferC target_02008c44
#define OperatorDelete_02002878 target_02002878_a0
#define ApplySpriteIfEnabled target_02005b84_a2
#define PlaySoundEffect target_02005ba4_a0
#define PlaySoundEffectAlt target_02005bb0_a0
#define LoadSceneResourceDefault target_02007a58_a3
#define LoadSceneBackgroundCharData target_02008a28_a4
#define SetSceneLayerParams target_02008ddc_a3
#define LoadTileResourceAt target_02008fac_a3
#define CopyTilemapRectangle target_0200906c_a8
#define SetSpriteAnimationIndex target_0200aa2c_a2
#define SetAnimationIfChanged target_0200aa6c_a2
#define LoadSceneResourceFile target_0200b0d8_a5
#define LoadSceneResourceMemory target_0200b1c0_a5
#define StartWidgetMotionDefault target_0200d75c_a6
#define UpdateAnimationTimer target_0200d814_a1
#define SetControlVisibility target_0200ea20_a2
#define AttachChildToVector_02010eb0 target_02010eb0_a2
#define SetSpriteAnimParams target_020118bc_a4
#define DestroyArray target_020b6020_a4
#define SetSpritePosition_021e920c target_021e920c_a3
#define InitStageActorWidget target_021ed56c_a1
#define ApplySceneLayerStep_021ed69c target_021ed69c_a4
#define ApplySceneLayerStep_021ed7c4 target_021ed7c4_a4
#define ApplySceneTileLayerStep target_021ed9a8_a4
#define ApplyStageBackgroundCue target_021edba4_a4
#define ApplySceneLayerStep_021edde4 target_021edde4_a4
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

typedef unsigned int uint;
typedef unsigned char byte;
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned long ulong;
typedef signed char sbyte;
typedef signed char schar;
typedef int bool;
typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef unsigned long long ulonglong;
typedef long long longlong;
typedef int code();
#define true 1
#define false 0
#define CARRY4(a,b) ((u32)(a) > ~(u32)(b))
#define SBORROW4(a,b) (((((u32)(a)^(u32)(b))&((u32)(a)- (u32)(b)^(u32)(a)))>>31)!=0)
#define SCARRY4(a,b) (((((u32)(a)^(u32)(b))^0xffffffffu)&((u32)(a)+(u32)(b)^(u32)(a)))>>31)
#define LZCOUNT(x) __clz((u32)(x))
#define SUB84(a,n) ((u32)((u64)(a)>>(8*(n))))
#define CONCAT31(a,b) (((u32)(a)<<8)|(u8)(b))
#define CONCAT11(a,b) (((u16)(u8)(a)<<8)|(u8)(b))
#define CONCAT22(a,b) (((u32)(u16)(a)<<16)|(u16)(b))
#define CONCAT44(a,b) (((u64)(u32)(a)<<32)|(u32)(b))
#define CONCAT12(a,b) (((u32)(u8)(a)<<16)|(u16)(b))
#define CONCAT13(a,b) (((u32)(u8)(a)<<24)|((u32)(b)&0xffffff))
#define CONCAT14(a,b) (((u64)(u8)(a)<<32)|(u32)(b))
#define SUB42(a,n) ((u16)((u32)(a)>>(8*(n))))
struct Data_NextMicrogameRandomValue_arg0 {
    u32 field_0;
    u32 field_4;
    u8 padding_8[4];
    u32 field_c;
    u32 field_10;
    u32 field_14;
    u32 * field_18;
    u32 field_1c;
    u32 field_20;
};
struct Data_DestructImageBuffer_arg0 {
    u32 field_0;
    u32 field_4;
};
struct Data_InitCanvasSurface_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
    u16 field_14;
    u8 padding_16[2];
    u32 field_18;
    u32 field_1c;
    u32 field_20;
    u32 field_24;
};
struct Data_FillBufferRange_arg0 {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_LoadCanvasCharFileWithFormat_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
    u16 field_14;
    u8 padding_16[2];
    u32 field_18;
    u32 field_1c;
    u32 field_20;
    u32 field_24;
};
struct Data_CopyTilesWithDefault_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u32 field_8;
};
struct Data_GetInputStateByte810_arg0 {
    u8 padding_0[2064];
    u8 field_810;
};
struct Data_CheckFileExistsWhenIdle_arg0_fieldd5030_field0 {
    u8 padding_0[36];
    u32 field_24;
    u32 field_28;
    u32 field_2c;
};
struct Data_CheckFileExistsWhenIdle_arg0_fieldd5030 {
    struct Data_CheckFileExistsWhenIdle_arg0_fieldd5030_field0 * field_0;
    u32 field_4;
    u32 field_8;
    u16 field_c;
    u16 field_e;
};
struct Data_CheckFileExistsWhenIdle_arg0 {
    u8 padding_0[872496];
    struct Data_CheckFileExistsWhenIdle_arg0_fieldd5030 * field_d5030;
    u8 padding_d5034[158];
    u8 field_d50d2;
};
struct Data_LoadSceneResourceDefault_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u16 field_8;
};
struct Data_LoadPaletteFromBuffer_arg1 {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_LoadPaletteFromBuffer_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u16 field_8;
};
struct Data_LoadSceneBackgroundCharData_arg1 {
    u32 field_0;
    u8 padding_4[4];
    u32 field_8;
};
struct Data_SetSceneLayerParams_arg0 {
    u8 padding_0[14];
    u16 field_e;
};
struct Data_FillTilemapRange_arg0 {
    u8 padding_0[8];
    u16 field_8;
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
struct Data_CopyTilemapRectangle_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[2];
    u16 field_a;
    u16 field_c;
    u16 field_e;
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
struct Data_SetAnimationIfChanged_arg0_field1c {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_SetAnimationIfChanged_arg0 {
    u8 padding_0[28];
    struct Data_SetAnimationIfChanged_arg0_field1c * field_1c;
    u8 padding_20[12];
    u32 field_2c;
    u8 padding_30[72];
    s16 field_78;
};
struct Data_LoadSceneResourceFile_arg0 {
    u8 padding_0[7136];
    u32 field_1be0;
};
struct Data_LoadSceneResourceMemory_arg2 {
    u32 field_0;
    u8 padding_4[4];
    u32 field_8;
};
struct Data_LoadSceneResourceMemory_arg0 {
    u8 padding_0[7136];
    u32 field_1be0;
};
struct Data_RegisterPaletteFromData_arg1 {
    u32 field_0;
    u8 padding_4[4];
    u32 field_8;
};
struct Data_RegisterTextureFromData_arg1 {
    u32 field_0;
    u8 padding_4[4];
    u32 field_8;
};
struct Data_StartWidgetMotionDefault_arg0 {
    u8 padding_0[20];
    u16 field_14;
    u16 field_16;
    u8 padding_18[8];
    u32 field_20;
    u32 field_24;
    u32 field_28;
};
struct Data_UpdateAnimationTimer_arg0 {
    u32 field_0;
    u32 field_4;
    u8 padding_8[8];
    u16 field_10;
    u8 padding_12[6];
    u16 field_18;
    u8 padding_1a[2];
    u8 field_1c;
    u8 padding_1d[7];
    u32 field_24;
};
struct Data_SetControlVisibility_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_AttachChildToVector_02010eb0_arg0 {
    u8 padding_0[200];
    u32 * field_c8;
    u32 field_cc;
    u32 field_d0;
};
struct Data_SetSpriteAnimParams_arg0_fielde4 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_SetSpriteAnimParams_arg0 {
    u8 padding_0[224];
    u32 field_e0;
    struct Data_SetSpriteAnimParams_arg0_fielde4 * field_e4;
    u8 padding_e8[12];
    u32 field_f4;
    u8 padding_f8[36];
    u32 field_11c;
    u32 field_120;
    u8 padding_124[28];
    s16 field_140;
    u8 padding_142[34];
    u16 field_164;
};
struct Data_DestructWidget_02012898_arg0 {
    u8 padding_0[68];
    u32 field_44;
    u32 field_48;
    u8 padding_4c[116];
    u32 * field_c0;
};
struct Data_func_ov023_021e8a2c_arg0 {
    u8 padding_0[271084];
    u32 field_422ec;
    u32 field_422f0;
    u32 field_422f4;
    u8 padding_422f8[4];
    u32 field_422fc;
    u32 field_42300;
    u32 field_42304;
    u8 padding_42308[4];
    u32 field_4230c;
    u32 field_42310;
    u32 field_42314;
    u8 padding_42318[4];
    u32 field_4231c;
    u32 field_42320;
    u32 field_42324;
};
struct Data_func_ov023_021e8e30_arg0_field45134 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov023_021e8e30_arg0_field452a4 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov023_021e8e30_arg0_field45414 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov023_021e8e30_arg0 {
    u8 padding_0[10188];
    u32 * field_27cc;
    u32 field_27d0;
    u32 field_27d4;
    u8 padding_27d8[260892];
    u32 field_422f4;
    u32 field_422f8;
    u8 padding_422fc[8];
    u32 field_42304;
    u32 field_42308;
    u8 padding_4230c[11508];
    u16 field_45000;
    u8 padding_45002[2];
    u32 field_45004;
    u32 field_45008;
    u32 field_4500c;
    u32 field_45010;
    u8 padding_45014[8];
    u8 field_4501c;
    u8 padding_4501d[71];
    u16 field_45064;
    u16 field_45066;
    u8 padding_45068[8];
    u8 field_45070;
    u8 field_45071;
    u8 padding_45072[190];
    u32 field_45130;
    struct Data_func_ov023_021e8e30_arg0_field45134 * field_45134;
    u8 padding_45138[12];
    u32 field_45144;
    u8 padding_45148[72];
    s16 field_45190;
    u8 padding_45192[34];
    u16 field_451b4;
    u8 padding_451b6[42];
    u8 field_451e0;
    u8 field_451e1;
    u8 padding_451e2[190];
    u32 field_452a0;
    struct Data_func_ov023_021e8e30_arg0_field452a4 * field_452a4;
    u8 padding_452a8[12];
    u32 field_452b4;
    u8 padding_452b8[72];
    s16 field_45300;
    u8 padding_45302[34];
    u16 field_45324;
    u8 padding_45326[42];
    u8 field_45350;
    u8 field_45351;
    u8 padding_45352[190];
    u32 field_45410;
    struct Data_func_ov023_021e8e30_arg0_field45414 * field_45414;
    u8 padding_45418[12];
    u32 field_45424;
    u8 padding_45428[72];
    s16 field_45470;
    u8 padding_45472[34];
    u16 field_45494;
    u8 padding_45496[42];
    u8 field_454c0;
    u8 field_454c1;
    u8 padding_454c2[190];
    u32 field_45580;
    u32 field_45584;
    u8 padding_45588[12];
    u32 field_45594;
    u8 padding_45598[72];
    s16 field_455e0;
    u8 padding_455e2[34];
    u16 field_45604;
    u8 padding_45606[42];
    u8 field_45630;
    u8 field_45631;
    u8 padding_45632[190];
    u32 field_456f0;
    u32 field_456f4;
    u8 padding_456f8[12];
    u32 field_45704;
    u8 padding_45708[72];
    s16 field_45750;
    u8 padding_45752[34];
    u16 field_45774;
    u8 padding_45776[10];
    u32 field_45780;
};
struct Data_func_ov023_021e920c_arg0 {
    u8 padding_0[20];
    u16 field_14;
    u16 field_16;
};
struct Data_func_ov023_021e9218_arg0 {
    u8 padding_0[282628];
    u32 field_45004;
    u32 field_45008;
    u32 field_4500c;
    u32 field_45010;
    u8 padding_45014[8];
    u8 field_4501c;
    u8 padding_4501d[1891];
    u32 field_45780;
};
struct Data_func_ov023_021e9844_arg0_field2704 {
    u8 padding_0[64];
    u32 field_40;
};
struct Data_func_ov023_021e9844_arg0 {
    u8 padding_0[9988];
    struct Data_func_ov023_021e9844_arg0_field2704 * field_2704;
    u8 padding_2708[196];
    u32 * field_27cc;
    u32 field_27d0;
    u32 field_27d4;
    u8 padding_27d8[260908];
    u32 field_42304;
    u32 field_42308;
    u8 padding_4230c[8];
    u32 field_42314;
    u32 field_42318;
    u8 padding_4231c[8];
    u32 field_42324;
    u32 field_42328;
    u8 padding_4232c[11476];
    u16 field_45000;
    u8 padding_45002[2];
    u32 field_45004;
    u32 field_45008;
    u32 field_4500c;
    u8 padding_45010[1952];
    u8 field_457b0;
    u8 field_457b1;
    u8 padding_457b2[190];
    u32 field_45870;
    u32 field_45874;
    u8 padding_45878[12];
    u32 field_45884;
    u8 padding_45888[72];
    s16 field_458d0;
    u8 padding_458d2[34];
    u16 field_458f4;
    u8 padding_458f6[42];
    u8 field_45920;
    u8 field_45921;
    u8 padding_45922[190];
    u32 field_459e0;
    u32 field_459e4;
    u8 padding_459e8[12];
    u32 field_459f4;
    u8 padding_459f8[72];
    s16 field_45a40;
    u8 padding_45a42[34];
    u16 field_45a64;
    u8 padding_45a66[42];
    u8 field_45a90;
    u8 field_45a91;
    u8 padding_45a92[190];
    u32 field_45b50;
    u32 field_45b54;
    u8 padding_45b58[12];
    u32 field_45b64;
    u8 padding_45b68[72];
    s16 field_45bb0;
    u8 padding_45bb2[34];
    u16 field_45bd4;
    u8 padding_45bd6[42];
    u8 field_45c00;
    u8 field_45c01;
    u8 padding_45c02[190];
    u32 field_45cc0;
    u32 field_45cc4;
    u8 padding_45cc8[12];
    u32 field_45cd4;
    u8 padding_45cd8[72];
    s16 field_45d20;
    u8 padding_45d22[34];
    u16 field_45d44;
    u8 padding_45d46[42];
    u8 field_45d70;
    u8 field_45d71;
    u8 padding_45d72[190];
    u32 field_45e30;
    u32 field_45e34;
    u8 padding_45e38[12];
    u32 field_45e44;
    u8 padding_45e48[72];
    s16 field_45e90;
    u8 padding_45e92[34];
    u16 field_45eb4;
    u8 padding_45eb6[42];
    u8 field_45ee0;
    u8 field_45ee1;
    u8 padding_45ee2[190];
    u32 field_45fa0;
    u32 field_45fa4;
    u8 padding_45fa8[12];
    u32 field_45fb4;
    u8 padding_45fb8[72];
    s16 field_46000;
    u8 padding_46002[34];
    u16 field_46024;
    u8 padding_46026[6];
    u16 field_4602c;
};
struct Data_func_ov023_021e9fd0_arg0 {
    u8 padding_0[266740];
    s32 field_411f4;
    u8 padding_411f8[15768];
    u32 field_44f90;
};
struct Data_func_ov023_021ea3b4_arg0 {
    u8 padding_0[266740];
    s32 field_411f4;
    u8 padding_411f8[15884];
    u32 field_45004;
    u32 field_45008;
    u32 field_4500c;
    u8 padding_45010[4184];
    u8 field_46068;
};
struct Data_func_ov023_021ea784_arg0 {
    u8 padding_0[277888];
    u8 field_43d80;
    u8 padding_43d81[4739];
    u32 field_45004;
    u32 field_45008;
    u32 field_4500c;
};
struct Data_func_ov023_021eaa00_arg0 {
    u8 padding_0[282628];
    u32 field_45004;
    u32 field_45008;
    u32 field_4500c;
    u8 padding_45010[4184];
    u8 field_46068;
};
struct Data_func_ov023_021eab18_arg0 {
    u8 padding_0[282628];
    u32 field_45004;
    u32 field_45008;
    u32 field_4500c;
    u8 padding_45010[4];
    u32 field_45014;
    u8 padding_45018[4176];
    u8 field_46068;
};
struct Data_func_ov023_021eacd0_arg0 {
    u8 padding_0[266740];
    u32 field_411f4;
    u8 padding_411f8[15884];
    u32 field_45004;
    u32 field_45008;
    u32 field_4500c;
};
struct Data_func_ov023_021eadc0_arg0 {
    u8 padding_0[266740];
    s32 field_411f4;
    u8 padding_411f8[11144];
    u8 field_43d80;
    u8 padding_43d81[1459];
    u8 field_44334;
    u8 field_44335;
    u8 padding_44336[2];
    u32 field_44338;
    u32 field_4433c;
    u8 field_44340;
    u8 padding_44341[7];
    u16 field_44348;
    u8 padding_4434a[2];
    u16 field_4434c;
    u16 field_4434e;
    u16 field_44350;
    u8 padding_44352[2];
    u8 field_44354;
    u8 padding_44355[7];
    u32 field_4435c;
    u8 padding_44360[336];
    u8 field_444b0;
    u8 padding_444b1[367];
    u8 field_44620;
};
struct Data_func_ov023_021eb554_arg0_field443f8 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov023_021eb554_arg0 {
    u8 padding_0[266740];
    s32 field_411f4;
    u8 padding_411f8[11144];
    u8 field_43d80;
    u8 padding_43d81[1459];
    u8 field_44334;
    u8 field_44335;
    u8 padding_44336[2];
    u32 field_44338;
    u32 field_4433c;
    u8 padding_44340[8];
    u16 field_44348;
    u8 padding_4434a[6];
    u16 field_44350;
    u8 padding_44352[2];
    u8 field_44354;
    u8 padding_44355[7];
    u32 field_4435c;
    u8 padding_44360[152];
    struct Data_func_ov023_021eb554_arg0_field443f8 * field_443f8;
    u8 padding_443fc[12];
    u32 field_44408;
    u8 padding_4440c[72];
    s16 field_44454;
};
struct Data_func_ov023_021eb7d8_arg0 {
    u8 padding_0[279348];
    u8 field_44334;
    u8 field_44335;
    u8 padding_44336[3278];
    u32 field_45004;
    u32 field_45008;
    u32 field_4500c;
};
struct Data_func_ov023_021eb904_arg0 {
    u8 padding_0[282512];
    u32 field_44f90;
    u8 padding_44f94[2032];
    u32 field_45784;
    u32 field_45788;
    u32 field_4578c;
    u8 padding_45790[32];
    u8 field_457b0;
    u8 field_457b1;
    u8 padding_457b2[2174];
    s32 field_46030;
    u8 padding_46034[40];
    u32 field_4605c;
};
struct Data_func_ov023_021ebbac_arg0 {
    u8 padding_0[266740];
    s32 field_411f4;
    u8 padding_411f8[8448];
    u32 field_432f8;
    u16 field_432fc;
    u8 padding_432fe[14];
    u32 field_4330c;
    u16 field_43310;
    u8 padding_43312[14];
    u32 field_43320;
    u16 field_43324;
    u8 padding_43326[14];
    u32 field_43334;
    u16 field_43338;
    u8 padding_4333a[7370];
    u32 field_45004;
    u32 field_45008;
    u32 field_4500c;
    u32 field_45010;
    u8 padding_45014[1904];
    u32 field_45784;
    u32 field_45788;
    s32 field_4578c;
    u8 padding_45790[32];
    u8 field_457b0;
    u8 field_457b1;
    u8 padding_457b2[366];
    u8 field_45920;
    u8 field_45921;
    u8 padding_45922[366];
    u8 field_45a90;
    u8 field_45a91;
    u8 padding_45a92[366];
    u8 field_45c00;
    u8 field_45c01;
    u8 padding_45c02[366];
    u8 field_45d70;
    u8 field_45d71;
    u8 padding_45d72[366];
    u8 field_45ee0;
    u8 field_45ee1;
    u8 padding_45ee2[334];
    s32 field_46030;
    u32 field_46034;
    u8 padding_46038[36];
    u32 field_4605c;
};
struct Data_func_ov023_021ec55c_arg0 {
    u8 padding_0[10020];
    u8 field_2724;
    u8 field_2725;
    u8 padding_2726[267866];
    u8 field_43d80;
    u8 padding_43d81[1459];
    u8 field_44334;
    u8 field_44335;
    u8 padding_44336[2];
    u32 field_44338;
    u32 field_4433c;
    u8 field_44340;
    u8 padding_44341[7];
    u16 field_44348;
    u8 padding_4434a[2];
    u16 field_4434c;
    u16 field_4434e;
    u16 field_44350;
    u8 padding_44352[2];
    u8 field_44354;
    u8 padding_44355[7];
    u32 field_4435c;
    u8 padding_44360[336];
    u8 field_444b0;
    u8 padding_444b1[367];
    u8 field_44620;
    u8 padding_44621[367];
    u8 field_44790;
};
struct Data_func_ov023_021ecfd4_arg0_field452a4 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov023_021ecfd4_arg0_field45414 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov023_021ecfd4_arg0 {
    u8 padding_0[282628];
    u32 field_45004;
    u32 field_45008;
    u32 field_4500c;
    u32 field_45010;
    u8 padding_45014[4];
    u32 field_45018;
    u8 field_4501c;
    u8 padding_4501d[451];
    u8 field_451e0;
    u8 field_451e1;
    u8 padding_451e2[194];
    struct Data_func_ov023_021ecfd4_arg0_field452a4 * field_452a4;
    u8 padding_452a8[12];
    u32 field_452b4;
    u8 padding_452b8[72];
    s16 field_45300;
    u8 padding_45302[78];
    u8 field_45350;
    u8 field_45351;
    u8 padding_45352[194];
    struct Data_func_ov023_021ecfd4_arg0_field45414 * field_45414;
    u8 padding_45418[12];
    u32 field_45424;
    u8 padding_45428[72];
    s16 field_45470;
    u8 padding_45472[78];
    u8 field_454c0;
    u8 field_454c1;
    u8 padding_454c2[366];
    u8 field_45630;
    u8 field_45631;
    u8 padding_45632[2614];
    u8 field_46068;
};
struct Data_func_ov023_021ed56c_arg0_field2704 {
    u8 padding_0[64];
    u32 field_40;
};
struct Data_func_ov023_021ed56c_arg0 {
    u8 padding_0[9988];
    struct Data_func_ov023_021ed56c_arg0_field2704 * field_2704;
};
struct Data_func_ov023_021ed69c_arg0 {
    u8 padding_0[282636];
    u32 field_4500c;
};
struct Data_func_ov023_021ed7c4_arg0 {
    u8 padding_0[282628];
    u32 field_45004;
    u32 field_45008;
};
struct Data_func_ov023_021ed9a8_arg0 {
    u8 padding_0[282636];
    u32 field_4500c;
    u32 field_45010;
};
struct Data_func_ov023_021edba4_arg0 {
    u8 padding_0[282628];
    u32 field_45004;
    u32 field_45008;
};
struct Data_func_ov023_021edde4_arg0 {
    u8 padding_0[282628];
    u32 field_45004;
    u32 field_45008;
};
extern s32 NextMicrogameRandomValue(struct Data_NextMicrogameRandomValue_arg0 *);
extern s32 LoadCanvasCharFileWithFormat(struct Data_LoadCanvasCharFileWithFormat_arg0 *, M2C_UNK *, s32, s32);
extern s32 LoadTwoResources(s32);
extern s32 FreeHeapLocked(s32);
extern s32 DestroySoundHandle(s32);
extern s32 CheckFileExistsWhenIdle(struct Data_CheckFileExistsWhenIdle_arg0 *, s32);
extern s32 GetSpriteShapeSizeIndex(s32);
extern s32 LoadAndRegisterPaletteFile(s32, s32, s32);
extern s32 LoadAndRegisterTextureFile(s32, s32, s32);
extern s32 LinearInterpolate(s32, s32, s32, s32, s32);
extern s32 InterpolateQuadratic(s32, s32, s32, s32, s32);
extern s32 StartInterpolationReversed(s32, s32, s32, s32, s32);
extern s32 DestructWidget_02012898();
extern s32 target_02012898_a1(struct Data_DestructWidget_02012898_arg0 *);
extern s32 DestructMicrogameRuntimeSceneBase();
extern s32 SetSceneTrackPitch();
extern s32 SetTrackTempoAndPitch();
extern u32 * RegisterPaletteFromData(u32 *, struct Data_RegisterPaletteFromData_arg1 *, s32);
extern u32 * RegisterTextureFromData(void *, struct Data_RegisterTextureFromData_arg1 *, s32);
extern u32 LoadPaletteFromBuffer(struct Data_LoadPaletteFromBuffer_arg0 *, struct Data_LoadPaletteFromBuffer_arg1 *, s32);
extern u64 _s32_div_f(s32, s32);
extern u64 RuntimeU32Div(u32, u32);
extern u8 target_01ffe200[];
extern u8 GetInputStateByte810(struct Data_GetInputStateByte810_arg0 *);
extern u8 target_020ba9c0[];
extern u8 target_020c0b70[];
extern u8 target_020c94f4[];
extern u8 target_020c97d8[];
extern u8 target_020ca010[];
extern u8 target_021a0a6c[];
extern u8 target_021a0ae4[];
extern u8 target_021a0af8[];
extern u8 target_021a0b34[];
extern u8 target_021a0b48[];
extern u8 target_021a0b5c[];
extern u8 target_021a0b70[];
extern u8 target_021a2c44[];
extern u8 target_021ee08c[];
extern u8 target_021ee098[];
extern u8 target_021ee0a4[];
extern u8 target_021ee0b0[];
extern u8 target_021ee0c8[];
extern u8 target_021ee104[];
extern u8 target_021ee106[];
extern u8 target_021ee148[];
extern u8 target_021ee14a[];
extern u8 target_021ee1d4[];
extern u8 BeginTransferPromptTransition[];
extern u8 InitializeSceneSpritePositions[];
extern u8 target_021ee3b4[];
extern u8 target_021ee438[];
extern u8 target_021ee43c[];
extern u8 target_021ee4c8[];
extern u8 target_021ee5e8[];
extern u8 target_021ee678[];
extern u8 target_021ee708[];
extern u8 target_021ee7a4[];
extern u8 target_021ee7a8[];
extern u8 target_021ee854[];
extern u8 target_021ee920[];
extern u8 target_021eea04[];
extern u8 target_021eea08[];
extern u8 target_021eeb1c[];
extern u8 target_021eec6c[];
extern u8 target_021eec70[];
extern u8 target_021eee20[];
extern u8 target_021eee26[];
extern u8 target_021eee2c[];
extern u8 target_021eee3c[];
extern u8 target_021efa8c[];
extern u8 target_021efad4[];
extern u8 target_021efb2c[];
extern u8 target_021efca4[];
extern u8 target_021efd30[];
extern u8 ReadTransferDateField[];
extern u8 target_021eff90[];
extern u8 target_021f03f4[];
extern u8 target_021f0400[];
extern u8 target_021f0410[];
extern u8 target_021f0420[];
extern u8 target_021f0430[];
extern u8 target_021f0440[];
extern u8 target_021f0d50[];
extern u8 target_02215d3c[];
extern u8 target_0221957c[];
extern u8 target_0223cecc[];
extern u8 target_0223d5b0[];
extern u8 target_0223db3c[];
extern u8 target_0223dfa0[];
extern u8 target_0223e3d0[];
extern u8 target_0223e4d4[];
extern u8 target_0223e594[];
extern u8 target_02241b28[];
extern u8 target_022426a4[];
extern u8 target_02243f7c[];
extern u8 target_02245a28[];
extern u8 target_022465c8[];
extern u8 target_02246c14[];
extern void * DestructImageBuffer();
extern void * target_01ff81fc_a1(struct Data_DestructImageBuffer_arg0 *);
extern void * DestructImageBufferC();
extern void InitCanvasSurface(struct Data_InitCanvasSurface_arg0 *, s32, u32);
extern void FillBufferRange(struct Data_FillBufferRange_arg0 *, s32);
extern void CopyTilesWithDefault(struct Data_CopyTilesWithDefault_arg0 *, s32, s32);
extern void OperatorDelete_02002878(void);
extern void ApplySpriteIfEnabled(s32, s32);
extern void PlaySoundEffect(void);
extern void PlaySoundEffectAlt(void);
extern void LoadSceneResourceDefault(struct Data_LoadSceneResourceDefault_arg0 *, M2C_UNK *, s32);
extern void LoadSceneBackgroundCharData(s32, struct Data_LoadSceneBackgroundCharData_arg1 *, s32, s32);
extern void SetSceneLayerParams(struct Data_SetSceneLayerParams_arg0 *, s16, s32);
extern void FillTilemapRange(struct Data_FillTilemapRange_arg0 *, u16);
extern void LoadTileResourceAt(struct Data_LoadTileResourceAt_arg0 *, s32, struct Data_LoadTileResourceAt_arg2 *);
extern void CopyTilemapRectangle(struct Data_CopyTilemapRectangle_arg0 *, s32, s32, u32, u32, void *, s32, s32);
extern void LoadScreenTilemap(struct Data_LoadScreenTilemap_arg0 *, M2C_UNK *, s32, s32);
extern void SetSpriteAnimationIndex(struct Data_SetSpriteAnimationIndex_arg0 *, s16);
extern void SetAnimationIfChanged(struct Data_SetAnimationIfChanged_arg0 *, s32);
extern void LoadSceneResourceFile(struct Data_LoadSceneResourceFile_arg0 *, s32, s32, s32, u8);
extern void LoadSceneResourceMemory(struct Data_LoadSceneResourceMemory_arg0 *, s32, struct Data_LoadSceneResourceMemory_arg2 *, s32, u8);
extern void StartWidgetMotionDefault(struct Data_StartWidgetMotionDefault_arg0 *, u8, s32, s32, s32, s32);
extern void UpdateAnimationTimer(struct Data_UpdateAnimationTimer_arg0 *);
extern void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
extern void AttachChildToVector_02010eb0(struct Data_AttachChildToVector_02010eb0_arg0 *, void *);
extern void SetSpriteAnimParams(struct Data_SetSpriteAnimParams_arg0 *, s32, s32, s32);
extern void DestroyArray(void *, s32, s32, void *);
extern void SetSpritePosition_021e920c(struct Data_func_ov023_021e920c_arg0 *, s16, s16);
extern void InitStageActorWidget(struct Data_func_ov023_021ed56c_arg0 *);
extern void ApplySceneLayerStep_021ed69c(struct Data_func_ov023_021ed69c_arg0 *, s32, M2C_UNK *, s32);
extern void ApplySceneLayerStep_021ed7c4(struct Data_func_ov023_021ed7c4_arg0 *, s32, M2C_UNK *, s32);
extern void ApplySceneTileLayerStep(struct Data_func_ov023_021ed9a8_arg0 *, s32, M2C_UNK *, s32);
extern void ApplyStageBackgroundCue(struct Data_func_ov023_021edba4_arg0 *, s32, M2C_UNK *, s32);
extern void ApplySceneLayerStep_021edde4(struct Data_func_ov023_021edde4_arg0 *, s32, M2C_UNK *, s32);

void InitMicrogameSceneDisplay_021e8a2c(struct Data_func_ov023_021e8a2c_arg0 *arg0)

{
  uint uVar1;
  uint *puVar2;
  int iVar3;
  
  LoadTwoResources(((u32)target_021f03f4));
  { int index0 = 0;
  do {
    LoadCanvasCharFileWithFormat((struct Data_LoadCanvasCharFileWithFormat_arg0 *)(arg0[1].padding_0 + index0 * 0x28 + 4),
                  *(int **)(index0 * 4 + ((u32)target_021efd30)),0,0);
    index0 = index0 + 1;
  } while (index0 < 0x24); }
  InitCanvasSurface((struct Data_InitCanvasSurface_arg0 *)(arg0[1].padding_0 + 0x5a4),1,1);
  FillBufferRange((struct Data_FillBufferRange_arg0 *)(arg0[1].padding_0 + 0x5a4),0);
  { int index0 = 0;
  do {
    LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + index0 * 0x14 + 0x5cc),
                  *(int **)(index0 * 4 + ((u32)ReadTransferDateField)),0,0);
    index0 = index0 + 1;
  } while (index0 < 0x35); }
  { int index0 = 0;
  do {
    LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + index0 * 0x14 + 0x9f0),
                  *(int **)(index0 * 4 + ((u32)target_021efca4)),0,0);
    index0 = index0 + 1;
  } while (index0 < 0x23); }
  { int index0 = 0;
  do {
    LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + index0 * 0x14 + 0xcac),
                  *(int **)(index0 * 4 + ((u32)target_021efad4)),0,0);
    index0 = index0 + 1;
  } while (index0 < 0x16); }
  { int index0 = 0;
  do {
    LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + index0 * 0x14 + 0xe64),
                  *(int **)(index0 * 4 + ((u32)target_021efa8c)),0,0);
    index0 = index0 + 1;
  } while (index0 < 0x12); }
  { int index0 = 0;
  do {
    LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + index0 * 0x14 + 0xfcc),
                  *(int **)(index0 * 4 + ((u32)target_021eee2c)),0,0);
    index0 = index0 + 1;
  } while (index0 < 4); }
  CopyTilesWithDefault((struct Data_CopyTilesWithDefault_arg0 *)(arg0[1].padding_0 + 0x5a4),0x27,0);
  FillTilemapRange((struct Data_FillTilemapRange_arg0 *)((u32)target_021a0b5c),0);
  if (arg0->field_422ec != 0) {
    FreeHeapLocked(arg0->field_422ec);
    arg0->field_422ec = 0;
  }
  if (arg0->field_422f0 != 0) {
    FreeHeapLocked(arg0->field_422f0);
    arg0->field_422f0 = 0;
  }
  uVar1 = LoadAndRegisterPaletteFile((int)&arg0->field_422f4,((u32)target_021f0400),0);
  arg0->field_422ec = uVar1;
  uVar1 = LoadAndRegisterTextureFile((int)arg0->padding_422f8,((u32)target_021f0410),0);
  arg0->field_422f0 = uVar1;
  if (arg0->field_422fc != 0) {
    FreeHeapLocked(arg0->field_422fc);
    arg0->field_422fc = 0;
  }
  if (arg0->field_42300 != 0) {
    FreeHeapLocked(arg0->field_42300);
    arg0->field_42300 = 0;
  }
  puVar2 = RegisterPaletteFromData(&arg0->field_42304,(struct Data_RegisterPaletteFromData_arg1 *)((u32)target_0223cecc),0);
  arg0->field_422fc = (uint)puVar2;
  puVar2 = RegisterTextureFromData(arg0->padding_42308,(struct Data_RegisterTextureFromData_arg1 *)((u32)target_0223d5b0),0);
  arg0->field_42300 = (uint)puVar2;
  if (arg0->field_4230c != 0) {
    FreeHeapLocked(arg0->field_4230c);
    arg0->field_4230c = 0;
  }
  if (arg0->field_42310 != 0) {
    FreeHeapLocked(arg0->field_42310);
    arg0->field_42310 = 0;
  }
  puVar2 = RegisterPaletteFromData(&arg0->field_42314,(struct Data_RegisterPaletteFromData_arg1 *)((u32)target_0223db3c),0);
  arg0->field_4230c = (uint)puVar2;
  puVar2 = RegisterTextureFromData(arg0->padding_42318,(struct Data_RegisterTextureFromData_arg1 *)((u32)target_0223dfa0),0);
  arg0->field_42310 = (uint)puVar2;
  if (arg0->field_4231c != 0) {
    FreeHeapLocked(arg0->field_4231c);
    arg0->field_4231c = 0;
  }
  if (arg0->field_42320 != 0) {
    FreeHeapLocked(arg0->field_42320);
    arg0->field_42320 = 0;
  }
  puVar2 = RegisterPaletteFromData(&arg0->field_42324,(struct Data_RegisterPaletteFromData_arg1 *)((u32)target_022465c8),0);
  arg0->field_4231c = (uint)puVar2;
  puVar2 = RegisterTextureFromData(arg0 + 1,(struct Data_RegisterTextureFromData_arg1 *)((u32)target_02246c14),0);
  arg0->field_42320 = (uint)puVar2;
  CheckFileExistsWhenIdle((struct Data_CheckFileExistsWhenIdle_arg0 *)((u32)target_020ca010),0x36);
  (*(u32 *)(target_020c94f4+0x30)) = 7;
  (*(u32 *)(target_020c94f4+0x158)) = 7;
  (*(u32 *)(target_020c94f4+0x68)) = 1;
  (*(u32 *)(target_020c94f4+0x6c)) = 1;
  (*(u32 *)(target_020c94f4+0x190)) = 1;
  (*(u32 *)(target_020c94f4+0x194)) = 1;
  return;
}
