/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitMicrogameSceneDisplay_021e8e14 ov024_021e8e14_usa_recovered_operand
#define LoadScreenTilemap target_02009380_a4
#define FreeHeapLocked target_0200274c_a1
#define RegisterPaletteFromData target_0200b2f4_a3
#define RegisterTextureFromData target_0200b3cc_a3
#define LoadCanvasCharFileWithFormat target_01ff8540_a4
#define LoadTwoResources target_0200136c_a1
#define CheckFileExistsWhenIdle target_0200604c_a2
#define LoadAndRegisterPaletteFile target_0200b288_a3
#define LoadAndRegisterTextureFile target_0200b360_a3
#define InitCanvasSurface target_01ff82f0_a3
#define FillBufferRange target_01ff8398_a2
#define CopyTilesWithDefault target_01ff87cc_a3
#define FillTilemapRange target_02008e20_a2
#define DestructControlWithVirtualCleanup target_02012838_a1
#define GetSceneActorPositionIndex target_021ef6ec_a3
#define DestroySoundHandle target_02005b70_a1
#define GetSpriteShapeSizeIndex target_02007eb0_a1
#define LinearInterpolate target_0200c4b8_a5
#define InterpolateQuadratic target_0200c4e8_a5
#define CubicInterpolate target_0200c51c_a5
#define StartInterpolationReversed target_0200c558_a5
#define DestructWidget_02012898 target_02012898
#define DestructMicrogameRuntimeSceneBase target_021deef0
#define SetSceneTrackPitch target_021e41c4
#define SetTrackTempoAndPitch target_021e42ec
#define GetMessageString target_0200c3cc_a2
#define LoadPaletteFromBuffer target_02007b0c_a3
#define _s32_div_f target_020b3f68_a2
#define GetInputStateByte810 target_020059d8_a1
#define EnterEditorState40AndLoadGraphics target_021efc28
#define ParseTransferDatesInRange target_021efc30
#define Thunk_DestructMicrogameScene_021efd44 target_021efd44
#define DecodeClampedDate target_021eff84
#define DragEditorTimelineCursor target_021f00d0
#define DestructImageBuffer target_01ff81fc
#define DestructImageBufferC target_02008c44
#define ReleaseImageBuffer target_01ff8364_a1
#define OperatorDelete_02002878 target_02002878_a0
#define ApplySpriteIfEnabled target_02005b84_a2
#define PlaySoundEffect target_02005ba4_a0
#define PlaySoundEffectAlt target_02005bb0_a0
#define LoadSceneResourceDefault target_02007a58_a3
#define LoadCharacterGraphicsFile target_020088e0_a4
#define LoadSceneBackgroundCharData target_02008a28_a4
#define SetSceneLayerParams target_02008ddc_a3
#define ReleaseTileBuffer target_02008dec_a1
#define FillTileRect_02008ec0 target_02008ec0_a6
#define LoadTileResourceAt target_02008fac_a3
#define CopyTilemapRectangle target_0200906c_a8
#define SetSpriteAnimationIndex target_0200aa2c_a2
#define SetAnimationIfChanged target_0200aa6c_a2
#define LoadSceneResourceFile target_0200b0d8_a5
#define LoadSceneResourceMemory target_0200b1c0_a5
#define LoadMessageBank target_0200c2e0_a2
#define FreeResourceSlot target_0200c390_a2
#define StartWidgetMotionDefault target_0200d75c
#define StartWidgetMotion target_0200d78c_a7
#define PushAnimationKeyframe target_0200d7bc_a8
#define UpdateAnimationTimer target_0200d814_a1
#define SetControlVisibility target_0200ea20_a2
#define AttachChildToVector_02010eb0 target_02010eb0_a2
#define SetSpriteAnimParams target_020118bc_a4
#define BuildTextGlyphs target_020123a0_a15
#define DestroyArray target_020b6020_a4
#define ReleaseScenePanelResources target_021eed68_a1
#define UpdateResultsSpriteAnimation target_021eef68_a2
#define SelectPrimaryResource target_021ef100_a2
#define SelectLowerBackgroundLayer target_021ef180_a2
#define SetPrimarySceneVariant target_021ef200_a2
#define UpdateLowerBackgroundLayer target_021ef2e0_a2
#define SelectPrimaryEntry target_021ef3c0_a2
#define SelectSecondaryEntry target_021ef448_a2
#define LoadTileResourcePairMain target_021ef4d0_a2
#define LoadTileResourcePairSub target_021ef564_a2
#define UpdateSceneScrollOffset_021ef5f8 target_021ef5f8_a2
#define SetScenePanelVisibility target_021ef674_a2
#define SetSceneActorPairPosition target_021ef748_a2
#define SetPanelSpriteYPositions target_021ef77c_a2
#define SetFourSpriteAnimations target_021ef7e8_a3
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
struct Data_ReleaseImageBuffer_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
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
struct Data_DestructImageBufferC_arg0 {
    u32 field_0;
    u32 field_4;
};
struct Data_SetSceneLayerParams_arg0 {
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
struct Data_FillTilemapRange_arg0 {
    u8 padding_0[8];
    u16 field_8;
};
struct Data_FillTileRect_02008ec0_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[2];
    u16 field_a;
    u16 field_c;
    u16 field_e;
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
struct Data_GetMessageString_result {
    u8 padding_0[1];
    s8 field_1;
    s8 field_2;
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
struct Data_StartWidgetMotion_arg0 {
    u8 padding_0[20];
    u16 field_14;
    u16 field_16;
    u8 padding_18[8];
    u32 field_20;
    u32 field_24;
    u32 field_28;
};
struct Data_PushAnimationKeyframe_arg0 {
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
struct Data_BuildTextGlyphs_arg0_field0 {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_DestructControlWithVirtualCleanup_arg0_field0 {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_DestructControlWithVirtualCleanup_arg0 {
    struct Data_DestructControlWithVirtualCleanup_arg0_field0 * field_0;
    u8 padding_4[196];
    u32 field_c8;
    u32 field_cc;
};
struct Data_DestructWidget_02012898_arg0 {
    u8 padding_0[68];
    u32 field_44;
    u32 field_48;
    u8 padding_4c[116];
    u32 * field_c0;
};
struct Data_func_ov024_021e8e14_arg0 {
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
    u8 padding_42328[8];
    u32 field_42330;
    u32 field_42334;
    u32 field_42338;
    u32 field_4233c;
    u16 field_42340;
    u8 padding_42342[2];
    u32 field_42344;
    u32 field_42348;
    u32 field_4234c;
    u32 field_42350;
    u8 padding_42354[2544];
    u32 field_42d44;
    u16 field_42d48;
    u16 field_42d4a;
    u16 field_42d4c;
    u16 field_42d4e;
    u8 padding_42d50[6964];
    u32 field_44884;
    u16 field_44888;
    u16 field_4488a;
    u16 field_4488c;
    u16 field_4488e;
};
struct Data_func_ov024_021e9340_arg0_field44a7c {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021e9340_arg0_field44bec {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021e9340_arg0_field44d5c {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021e9340_arg0_field44ecc {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021e9340_arg0_field4531c {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021e9340_arg0_field4548c {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021e9340_arg0_field45a4c {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021e9340_arg0 {
    u8 padding_0[10188];
    u32 * field_27cc;
    u32 field_27d0;
    u32 field_27d4;
    u8 padding_27d8[260892];
    u32 field_422f4;
    u32 field_422f8;
    u8 padding_422fc[9292];
    u32 field_44748;
    u8 padding_4474c[816];
    struct Data_func_ov024_021e9340_arg0_field44a7c * field_44a7c;
    u8 padding_44a80[12];
    u32 field_44a8c;
    u8 padding_44a90[72];
    s16 field_44ad8;
    u8 padding_44ada[274];
    struct Data_func_ov024_021e9340_arg0_field44bec * field_44bec;
    u8 padding_44bf0[12];
    u32 field_44bfc;
    u8 padding_44c00[72];
    s16 field_44c48;
    u8 padding_44c4a[274];
    struct Data_func_ov024_021e9340_arg0_field44d5c * field_44d5c;
    u8 padding_44d60[12];
    u32 field_44d6c;
    u8 padding_44d70[72];
    s16 field_44db8;
    u8 padding_44dba[274];
    struct Data_func_ov024_021e9340_arg0_field44ecc * field_44ecc;
    u8 padding_44ed0[12];
    u32 field_44edc;
    u8 padding_44ee0[72];
    s16 field_44f28;
    u8 padding_44f2a[410];
    u16 field_450c4;
    u8 padding_450c6[34];
    u8 field_450e8;
    u8 field_450e9;
    u8 padding_450ea[366];
    u8 field_45258;
    u8 field_45259;
    u8 padding_4525a[190];
    u32 field_45318;
    struct Data_func_ov024_021e9340_arg0_field4531c * field_4531c;
    u8 padding_45320[12];
    u32 field_4532c;
    u8 padding_45330[72];
    s16 field_45378;
    u8 padding_4537a[34];
    u16 field_4539c;
    u8 padding_4539e[42];
    u8 field_453c8;
    u8 field_453c9;
    u8 padding_453ca[190];
    u32 field_45488;
    struct Data_func_ov024_021e9340_arg0_field4548c * field_4548c;
    u8 padding_45490[12];
    u32 field_4549c;
    u8 padding_454a0[72];
    s16 field_454e8;
    u8 padding_454ea[34];
    u16 field_4550c;
    u8 padding_4550e[1342];
    struct Data_func_ov024_021e9340_arg0_field45a4c * field_45a4c;
    u8 padding_45a50[12];
    u32 field_45a5c;
    u8 padding_45a60[72];
    s16 field_45aa8;
    u8 padding_45aaa[266];
    u32 field_45bb4;
    u32 field_45bb8;
    u32 field_45bbc;
    u8 padding_45bc0[1860];
    u8 field_46304;
    u8 field_46305;
    u8 field_46306;
};
struct Data_func_ov024_021e9aec_arg0 {
    u8 padding_0[271092];
    u32 field_422f4;
    u8 padding_422f8[9296];
    s32 field_44748;
    u32 field_4474c;
    u32 field_44750;
    u8 padding_44754[12];
    u32 field_44760;
    u32 field_44764;
    u8 padding_44768[5196];
    u32 field_45bb4;
    u32 field_45bb8;
};
struct Data_func_ov024_021eb46c_arg0_field2704 {
    u8 padding_0[64];
    u32 field_40;
};
struct Data_func_ov024_021eb46c_arg0_field4329c {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021eb46c_arg0_field4340c {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021eb46c_arg0_field4357c {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021eb46c_arg0_field436ec {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021eb46c_arg0_field4385c {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021eb46c_arg0_field439cc {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021eb46c_arg0_field43b3c {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021eb46c_arg0_field43cac {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021eb46c_arg0_field43e1c {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021eb46c_arg0_field43f8c {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021eb46c_arg0_field4426c {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021eb46c_arg0_field443dc {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021eb46c_arg0_field4454c {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021eb46c_arg0_field46100 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021eb46c_arg0_field46270 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021eb46c_arg0 {
    u8 padding_0[9988];
    struct Data_func_ov024_021eb46c_arg0_field2704 * field_2704;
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
    u8 padding_4232c[3388];
    u8 field_43068;
    u8 field_43069;
    u8 padding_4306a[558];
    u32 field_43298;
    struct Data_func_ov024_021eb46c_arg0_field4329c * field_4329c;
    u8 padding_432a0[12];
    u32 field_432ac;
    u8 padding_432b0[72];
    s16 field_432f8;
    u8 padding_432fa[34];
    u16 field_4331c;
    u8 padding_4331e[234];
    u32 field_43408;
    struct Data_func_ov024_021eb46c_arg0_field4340c * field_4340c;
    u8 padding_43410[12];
    u32 field_4341c;
    u8 padding_43420[72];
    s16 field_43468;
    u8 padding_4346a[34];
    u16 field_4348c;
    u8 padding_4348e[238];
    struct Data_func_ov024_021eb46c_arg0_field4357c * field_4357c;
    u8 padding_43580[12];
    u32 field_4358c;
    u8 padding_43590[72];
    s16 field_435d8;
    u8 padding_435da[274];
    struct Data_func_ov024_021eb46c_arg0_field436ec * field_436ec;
    u8 padding_436f0[12];
    u32 field_436fc;
    u8 padding_43700[72];
    s16 field_43748;
    u8 padding_4374a[274];
    struct Data_func_ov024_021eb46c_arg0_field4385c * field_4385c;
    u8 padding_43860[12];
    u32 field_4386c;
    u8 padding_43870[72];
    s16 field_438b8;
    u8 padding_438ba[274];
    struct Data_func_ov024_021eb46c_arg0_field439cc * field_439cc;
    u8 padding_439d0[12];
    u32 field_439dc;
    u8 padding_439e0[72];
    s16 field_43a28;
    u8 padding_43a2a[274];
    struct Data_func_ov024_021eb46c_arg0_field43b3c * field_43b3c;
    u8 padding_43b40[12];
    u32 field_43b4c;
    u8 padding_43b50[72];
    s16 field_43b98;
    u8 padding_43b9a[274];
    struct Data_func_ov024_021eb46c_arg0_field43cac * field_43cac;
    u8 padding_43cb0[12];
    u32 field_43cbc;
    u8 padding_43cc0[72];
    s16 field_43d08;
    u8 padding_43d0a[274];
    struct Data_func_ov024_021eb46c_arg0_field43e1c * field_43e1c;
    u8 padding_43e20[12];
    u32 field_43e2c;
    u8 padding_43e30[72];
    s16 field_43e78;
    u8 padding_43e7a[274];
    struct Data_func_ov024_021eb46c_arg0_field43f8c * field_43f8c;
    u8 padding_43f90[12];
    u32 field_43f9c;
    u8 padding_43fa0[72];
    s16 field_43fe8;
    u8 padding_43fea[42];
    u16 field_44014;
    u8 padding_44016[34];
    u8 field_44038;
    u8 field_44039;
    u8 padding_4403a[190];
    u32 field_440f8;
    u32 field_440fc;
    u8 padding_44100[12];
    u32 field_4410c;
    u8 padding_44110[72];
    s16 field_44158;
    u8 padding_4415a[34];
    u16 field_4417c;
    u8 padding_4417e[234];
    u32 field_44268;
    struct Data_func_ov024_021eb46c_arg0_field4426c * field_4426c;
    u8 padding_44270[12];
    u32 field_4427c;
    u8 padding_44280[72];
    s16 field_442c8;
    u8 padding_442ca[34];
    u16 field_442ec;
    u8 padding_442ee[234];
    u32 field_443d8;
    struct Data_func_ov024_021eb46c_arg0_field443dc * field_443dc;
    u8 padding_443e0[12];
    u32 field_443ec;
    u8 padding_443f0[72];
    s16 field_44438;
    u8 padding_4443a[34];
    u16 field_4445c;
    u8 padding_4445e[238];
    struct Data_func_ov024_021eb46c_arg0_field4454c * field_4454c;
    u8 padding_44550[12];
    u32 field_4455c;
    u8 padding_44560[72];
    s16 field_445a8;
    u8 padding_445aa[414];
    s32 field_44748;
    u32 field_4474c;
    u32 field_44750;
    u8 padding_44754[8];
    u32 field_4475c;
    u32 field_44760;
    u32 field_44764;
    u8 padding_44768[284];
    u32 field_44884;
    u16 field_44888;
    u16 field_4488a;
    u16 field_4488c;
    u8 padding_4488e[4914];
    u8 field_45bc0;
    u8 field_45bc1;
    u8 padding_45bc2[1110];
    u16 field_46018;
    u8 padding_4601a[22];
    u16 field_46030;
    u16 field_46032;
    u8 padding_46034[8];
    u8 field_4603c;
    u8 field_4603d;
    u8 padding_4603e[190];
    u32 field_460fc;
    struct Data_func_ov024_021eb46c_arg0_field46100 * field_46100;
    u8 padding_46104[12];
    u32 field_46110;
    u8 padding_46114[72];
    s16 field_4615c;
    u8 padding_4615e[34];
    u16 field_46180;
    u8 padding_46182[42];
    u8 field_461ac;
    u8 field_461ad;
    u8 padding_461ae[190];
    u32 field_4626c;
    struct Data_func_ov024_021eb46c_arg0_field46270 * field_46270;
    u8 padding_46274[12];
    u32 field_46280;
    u8 padding_46284[72];
    s16 field_462cc;
    u8 padding_462ce[34];
    u16 field_462f0;
};
struct Data_func_ov024_021ebfcc_arg0_field4329c {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021ebfcc_arg0 {
    u8 padding_0[266740];
    u32 field_411f4;
    u8 padding_411f8[8356];
    struct Data_func_ov024_021ebfcc_arg0_field4329c * field_4329c;
    u8 padding_432a0[12];
    u32 field_432ac;
    u8 padding_432b0[4];
    u32 field_432b4;
    u8 padding_432b8[64];
    s16 field_432f8;
    u8 padding_432fa[5198];
    u32 field_44748;
    u32 field_4474c;
    u32 field_44750;
};
struct Data_func_ov024_021ec920_arg0_field4329c {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021ec920_arg0 {
    u8 padding_0[266740];
    u32 field_411f4;
    u8 padding_411f8[7712];
    s16 field_43018;
    u8 padding_4301a[446];
    u8 field_431d8;
    u8 field_431d9;
    u8 padding_431da[194];
    struct Data_func_ov024_021ec920_arg0_field4329c * field_4329c;
    u8 padding_432a0[12];
    u32 field_432ac;
    u8 padding_432b0[4];
    u32 field_432b4;
    u8 padding_432b8[64];
    s16 field_432f8;
    u8 padding_432fa[1838];
    s16 field_43a28;
    u8 padding_43a2a[366];
    s16 field_43b98;
    u8 padding_43b9a[366];
    s16 field_43d08;
    u8 padding_43d0a[366];
    s16 field_43e78;
    u8 padding_43e7a[2254];
    u32 field_44748;
    u32 field_4474c;
    u32 field_44750;
    u8 padding_44754[4];
    u32 field_44758;
};
struct Data_func_ov024_021eca2c_arg0_field4329c {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021eca2c_arg0_field4340c {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021eca2c_arg0_field4357c {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021eca2c_arg0 {
    u8 padding_0[266740];
    u32 field_411f4;
    u8 padding_411f8[7712];
    s16 field_43018;
    u8 padding_4301a[446];
    u8 field_431d8;
    u8 field_431d9;
    u8 padding_431da[194];
    struct Data_func_ov024_021eca2c_arg0_field4329c * field_4329c;
    u8 padding_432a0[12];
    u32 field_432ac;
    u8 padding_432b0[4];
    u32 field_432b4;
    u8 padding_432b8[64];
    s16 field_432f8;
    u8 padding_432fa[78];
    u8 field_43348;
    u8 field_43349;
    u8 padding_4334a[194];
    struct Data_func_ov024_021eca2c_arg0_field4340c * field_4340c;
    u8 padding_43410[12];
    u32 field_4341c;
    u8 padding_43420[72];
    s16 field_43468;
    u8 padding_4346a[274];
    struct Data_func_ov024_021eca2c_arg0_field4357c * field_4357c;
    u8 padding_43580[12];
    u32 field_4358c;
    u8 padding_43590[72];
    s16 field_435d8;
    u8 padding_435da[2482];
    u32 field_43f8c;
    u8 padding_43f90[12];
    u32 field_43f9c;
    u8 padding_43fa0[72];
    s16 field_43fe8;
    u8 padding_43fea[1886];
    u32 field_44748;
    u32 field_4474c;
    u32 field_44750;
    u32 field_44754;
    u8 padding_44758[7087];
    u8 field_46307;
};
struct Data_func_ov024_021ecb6c_arg0_field4329c {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021ecb6c_arg0_field4340c {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021ecb6c_arg0_field4357c {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021ecb6c_arg0_field440fc {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021ecb6c_arg0_field4426c {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021ecb6c_arg0_field4454c {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021ecb6c_arg0 {
    u8 padding_0[266740];
    u32 field_411f4;
    u8 padding_411f8[7712];
    s16 field_43018;
    u8 padding_4301a[446];
    u8 field_431d8;
    u8 field_431d9;
    u8 padding_431da[194];
    struct Data_func_ov024_021ecb6c_arg0_field4329c * field_4329c;
    u8 padding_432a0[12];
    u32 field_432ac;
    u8 padding_432b0[4];
    u32 field_432b4;
    u8 padding_432b8[64];
    s16 field_432f8;
    u8 padding_432fa[78];
    u8 field_43348;
    u8 field_43349;
    u8 padding_4334a[194];
    struct Data_func_ov024_021ecb6c_arg0_field4340c * field_4340c;
    u8 padding_43410[12];
    u32 field_4341c;
    u8 padding_43420[72];
    s16 field_43468;
    u8 padding_4346a[274];
    struct Data_func_ov024_021ecb6c_arg0_field4357c * field_4357c;
    u8 padding_43580[12];
    u32 field_4358c;
    u8 padding_43590[72];
    s16 field_435d8;
    u8 padding_435da[2642];
    u16 field_4402c;
    u16 field_4402e;
    u8 padding_44030[8];
    u8 field_44038;
    u8 field_44039;
    u8 padding_4403a[194];
    struct Data_func_ov024_021ecb6c_arg0_field440fc * field_440fc;
    u8 padding_44100[12];
    u32 field_4410c;
    u8 padding_44110[72];
    s16 field_44158;
    u8 padding_4415a[78];
    u8 field_441a8;
    u8 field_441a9;
    u8 padding_441aa[194];
    struct Data_func_ov024_021ecb6c_arg0_field4426c * field_4426c;
    u8 padding_44270[12];
    u32 field_4427c;
    u8 padding_44280[72];
    s16 field_442c8;
    u8 padding_442ca[642];
    struct Data_func_ov024_021ecb6c_arg0_field4454c * field_4454c;
    u8 padding_44550[12];
    u32 field_4455c;
    u8 padding_44560[72];
    s16 field_445a8;
    u8 padding_445aa[414];
    u32 field_44748;
    u32 field_4474c;
    u32 field_44750;
    s32 field_44754;
};
struct Data_func_ov024_021ecf38_arg0 {
    u8 padding_0[266740];
    u32 field_411f4;
    u8 padding_411f8[8356];
    u32 field_4329c;
    u8 padding_432a0[12];
    u32 field_432ac;
    u8 padding_432b0[72];
    s16 field_432f8;
    u8 padding_432fa[3218];
    u32 field_43f8c;
    u8 padding_43f90[12];
    u32 field_43f9c;
    u8 padding_43fa0[72];
    s16 field_43fe8;
    u8 padding_43fea[1886];
    s32 field_44748;
    u32 field_4474c;
    u32 field_44750;
    u32 field_44754;
    u8 padding_44758[8];
    u32 field_44760;
    u32 field_44764;
    u8 padding_44768[7071];
    u8 field_46307;
};
struct Data_func_ov024_021ed19c_arg0 {
    u8 padding_0[266740];
    u32 field_411f4;
    u8 padding_411f8[8356];
    u32 field_4329c;
    u8 padding_432a0[12];
    u32 field_432ac;
    u8 padding_432b0[72];
    s16 field_432f8;
    u8 padding_432fa[3390];
    u8 field_44038;
    u8 field_44039;
    u8 padding_4403a[194];
    u32 field_440fc;
    u8 padding_44100[12];
    u32 field_4410c;
    u8 padding_44110[72];
    s16 field_44158;
    u8 padding_4415a[78];
    u8 field_441a8;
    u8 field_441a9;
    u8 padding_441aa[194];
    u32 field_4426c;
    u8 padding_44270[12];
    u32 field_4427c;
    u8 padding_44280[72];
    s16 field_442c8;
    u8 padding_442ca[1150];
    s32 field_44748;
    u32 field_4474c;
    u32 field_44750;
    s32 field_44754;
    u8 padding_44758[8];
    u32 field_44760;
    u32 field_44764;
};
struct Data_func_ov024_021ed43c_arg0_field4426c {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021ed43c_arg0_field443dc {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021ed43c_arg0_field4454c {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021ed43c_arg0 {
    u8 padding_0[266740];
    u32 field_411f4;
    u8 padding_411f8[8356];
    u32 field_4329c;
    u8 padding_432a0[12];
    u32 field_432ac;
    u8 padding_432b0[72];
    s16 field_432f8;
    u8 padding_432fa[3954];
    struct Data_func_ov024_021ed43c_arg0_field4426c * field_4426c;
    u8 padding_44270[12];
    u32 field_4427c;
    u8 padding_44280[72];
    s16 field_442c8;
    u8 padding_442ca[274];
    struct Data_func_ov024_021ed43c_arg0_field443dc * field_443dc;
    u8 padding_443e0[12];
    u32 field_443ec;
    u8 padding_443f0[72];
    s16 field_44438;
    u8 padding_4443a[274];
    struct Data_func_ov024_021ed43c_arg0_field4454c * field_4454c;
    u8 padding_44550[12];
    u32 field_4455c;
    u8 padding_44560[72];
    s16 field_445a8;
    u8 padding_445aa[414];
    u32 field_44748;
    u32 field_4474c;
    u32 field_44750;
};
struct Data_func_ov024_021ed840_arg0_field4454c {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021ed840_arg0 {
    u8 padding_0[266740];
    u32 field_411f4;
    u8 padding_411f8[8356];
    u32 field_4329c;
    u8 padding_432a0[12];
    u32 field_432ac;
    u8 padding_432b0[72];
    s16 field_432f8;
    u8 padding_432fa[4690];
    struct Data_func_ov024_021ed840_arg0_field4454c * field_4454c;
    u8 padding_44550[12];
    u32 field_4455c;
    u8 padding_44560[72];
    s16 field_445a8;
    u8 padding_445aa[414];
    u32 field_44748;
    u32 field_4474c;
    u32 field_44750;
};
struct Data_func_ov024_021edbbc_arg0_field46100 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021edbbc_arg0_field46270 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021edbbc_arg0 {
    u8 padding_0[266744];
    s32 field_411f8;
    u32 field_411fc;
    u8 padding_41200[6980];
    u32 field_42d44;
    u16 field_42d48;
    u8 padding_42d4a[258];
    u32 field_42e4c;
    u8 padding_42e50[12];
    u32 field_42e5c;
    u8 padding_42e60[72];
    s16 field_42ea8;
    u8 padding_42eaa[274];
    u32 field_42fbc;
    u8 padding_42fc0[12];
    u32 field_42fcc;
    u8 padding_42fd0[72];
    s16 field_43018;
    u8 padding_4301a[78];
    u8 field_43068;
    u8 field_43069;
    u8 padding_4306a[194];
    u32 field_4312c;
    u8 padding_43130[12];
    u32 field_4313c;
    u8 padding_43140[72];
    s16 field_43188;
    u8 padding_4318a[78];
    u8 field_431d8;
    u8 field_431d9;
    u8 padding_431da[5162];
    u8 field_44604;
    u8 padding_44605[323];
    s32 field_44748;
    u32 field_4474c;
    u32 field_44750;
    u8 padding_44754[8];
    u32 field_4475c;
    u32 field_44760;
    u32 field_44764;
    u8 padding_44768[5212];
    u32 field_45bc4;
    u8 field_45bc8;
    u8 padding_45bc9[1139];
    u8 field_4603c;
    u8 field_4603d;
    u8 padding_4603e[194];
    struct Data_func_ov024_021edbbc_arg0_field46100 * field_46100;
    u8 padding_46104[12];
    u32 field_46110;
    u8 padding_46114[72];
    s16 field_4615c;
    u8 padding_4615e[78];
    u8 field_461ac;
    u8 field_461ad;
    u8 padding_461ae[194];
    struct Data_func_ov024_021edbbc_arg0_field46270 * field_46270;
    u8 padding_46274[12];
    u32 field_46280;
    u8 padding_46284[72];
    s16 field_462cc;
};
struct Data_func_ov024_021ee330_arg0_field4340c {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021ee330_arg0_field4357c {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021ee330_arg0_field4454c {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021ee330_arg0 {
    u8 padding_0[10020];
    u8 field_2724;
    u8 field_2725;
    u8 padding_2726[264882];
    u8 field_431d8;
    u8 field_431d9;
    u8 padding_431da[366];
    u8 field_43348;
    u8 field_43349;
    u8 padding_4334a[194];
    struct Data_func_ov024_021ee330_arg0_field4340c * field_4340c;
    u8 padding_43410[12];
    u32 field_4341c;
    u8 padding_43420[72];
    s16 field_43468;
    u8 padding_4346a[274];
    struct Data_func_ov024_021ee330_arg0_field4357c * field_4357c;
    u8 padding_43580[12];
    u32 field_4358c;
    u8 padding_43590[72];
    s16 field_435d8;
    u8 padding_435da[3954];
    struct Data_func_ov024_021ee330_arg0_field4454c * field_4454c;
    u8 padding_44550[12];
    u32 field_4455c;
    u8 padding_44560[72];
    s16 field_445a8;
    u8 padding_445aa[426];
    u32 field_44754;
};
struct Data_func_ov024_021ee408_arg0 {
    u8 padding_0[280404];
    s32 field_44754;
    u8 padding_44758[8];
    u32 field_44760;
    u32 field_44764;
};
struct Data_func_ov024_021ee584_arg0_field436ec {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021ee584_arg0 {
    u8 padding_0[9972];
    u32 * field_26f4;
    u32 field_26f8;
    u32 field_26fc;
    u8 padding_2700[265288];
    u8 field_43348;
    u8 field_43349;
    u8 padding_4334a[2];
    u32 field_4334c;
    u32 field_43350;
    u8 field_43354;
    u8 padding_43355[7];
    u16 field_4335c;
    u8 padding_4335e[2];
    u16 field_43360;
    u16 field_43362;
    u16 field_43364;
    u8 padding_43366[2];
    u8 field_43368;
    u8 padding_43369[7];
    u32 field_43370;
    u8 padding_43374[336];
    u8 field_434c4;
    u8 padding_434c5[551];
    struct Data_func_ov024_021ee584_arg0_field436ec * field_436ec;
    u8 padding_436f0[12];
    u32 field_436fc;
    u8 padding_43700[72];
    s16 field_43748;
    u8 padding_4374a[4094];
    u32 field_44748;
    u32 field_4474c;
    u32 field_44750;
    u8 padding_44754[8];
    u32 field_4475c;
};
struct Data_func_ov024_021eeca4_arg0 {
    u8 padding_0[280392];
    s32 field_44748;
    u32 field_4474c;
    u32 field_44750;
    u8 padding_44754[12];
    u32 field_44760;
    u32 field_44764;
};
struct Data_func_ov024_021eed68_arg0_field2704 {
    u8 padding_0[64];
    u32 field_40;
};
struct Data_func_ov024_021eed68_arg0 {
    u8 padding_0[9988];
    struct Data_func_ov024_021eed68_arg0_field2704 * field_2704;
    u8 padding_2708[270716];
    u32 field_44884;
    u16 field_44888;
    u16 field_4488a;
    u16 field_4488c;
};
struct Data_func_ov024_021eef68_arg0_field42e4c {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021eef68_arg0_field42fbc {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021eef68_arg0_field4312c {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov024_021eef68_arg0 {
    u8 padding_0[273996];
    struct Data_func_ov024_021eef68_arg0_field42e4c * field_42e4c;
    u8 padding_42e50[12];
    u32 field_42e5c;
    u8 padding_42e60[72];
    s16 field_42ea8;
    u8 padding_42eaa[274];
    struct Data_func_ov024_021eef68_arg0_field42fbc * field_42fbc;
    u8 padding_42fc0[12];
    u32 field_42fcc;
    u8 padding_42fd0[72];
    s16 field_43018;
    u8 padding_4301a[78];
    u8 field_43068;
    u8 field_43069;
    u8 padding_4306a[194];
    struct Data_func_ov024_021eef68_arg0_field4312c * field_4312c;
    u8 padding_43130[12];
    u32 field_4313c;
    u8 padding_43140[72];
    s16 field_43188;
};
struct Data_func_ov024_021ef200_arg0 {
    u8 padding_0[280416];
    u32 field_44760;
};
struct Data_func_ov024_021ef2e0_arg0 {
    u8 padding_0[280420];
    u32 field_44764;
};
struct Data_func_ov024_021ef4d0_arg0 {
    u8 padding_0[280416];
    u32 field_44760;
};
struct Data_func_ov024_021ef564_arg0 {
    u8 padding_0[280420];
    u32 field_44764;
};
struct Data_func_ov024_021ef5f8_arg0 {
    u8 padding_0[280392];
    s32 field_44748;
    u32 field_4474c;
    u32 field_44750;
};
struct Data_func_ov024_021ef674_arg0 {
    u8 padding_0[274456];
    s16 field_43018;
    u8 padding_4301a[78];
    u8 field_43068;
    u8 field_43069;
};
struct Data_func_ov024_021ef7e8_arg0 {
    u8 padding_0[276940];
    u32 field_439cc;
    u8 padding_439d0[12];
    u32 field_439dc;
    u8 padding_439e0[72];
    s16 field_43a28;
    u8 padding_43a2a[274];
    u32 field_43b3c;
    u8 padding_43b40[12];
    u32 field_43b4c;
    u8 padding_43b50[72];
    s16 field_43b98;
    u8 padding_43b9a[274];
    u32 field_43cac;
    u8 padding_43cb0[12];
    u32 field_43cbc;
    u8 padding_43cc0[72];
    s16 field_43d08;
    u8 padding_43d0a[274];
    u32 field_43e1c;
    u8 padding_43e20[12];
    u32 field_43e2c;
    u8 padding_43e30[72];
    s16 field_43e78;
};
extern M2C_UNK ** DestructControlWithVirtualCleanup(struct Data_DestructControlWithVirtualCleanup_arg0 *);
extern s16 GetSceneActorPositionIndex(s32, s32, s32);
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
extern s32 CubicInterpolate(s32, s32, s32, s32, s32);
extern s32 StartInterpolationReversed(s32, s32, s32, s32, s32);
extern s32 DestructWidget_02012898();
extern s32 target_02012898_a1(struct Data_DestructWidget_02012898_arg0 *);
extern s32 DestructMicrogameRuntimeSceneBase();
extern s32 SetSceneTrackPitch();
extern s32 SetTrackTempoAndPitch();
extern struct Data_GetMessageString_result * GetMessageString(M2C_UNK *, s32);
extern u32 * RegisterPaletteFromData(u32 *, struct Data_RegisterPaletteFromData_arg1 *, s32);
extern u32 * RegisterTextureFromData(void *, struct Data_RegisterTextureFromData_arg1 *, s32);
extern u32 LoadPaletteFromBuffer(struct Data_LoadPaletteFromBuffer_arg0 *, struct Data_LoadPaletteFromBuffer_arg1 *, s32);
extern u64 _s32_div_f(s32, s32);
extern u8 GetInputStateByte810(struct Data_GetInputStateByte810_arg0 *);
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
extern u8 target_021a2760[];
extern u8 target_021ef900[];
extern u8 target_021ef908[];
extern u8 target_021ef924[];
extern u8 target_021ef958[];
extern u8 target_021ef95c[];
extern u8 target_021ef960[];
extern u8 target_021ef964[];
extern u8 target_021ef968[];
extern u8 target_021ef9a8[];
extern u8 target_021efa44[];
extern u8 EnterEditorState40AndLoadGraphics[];
extern u8 target_021efc2c[];
extern u8 ParseTransferDatesInRange[];
extern u8 target_021efc34[];
extern u8 target_021efc38[];
extern u8 target_021efd40[];
extern u8 Thunk_DestructMicrogameScene_021efd44[];
extern u8 target_021efd48[];
extern u8 target_021efd4c[];
extern u8 target_021efd50[];
extern u8 target_021efe58[];
extern u8 target_021efe5c[];
extern u8 target_021efe60[];
extern u8 target_021efe64[];
extern u8 target_021efe68[];
extern u8 DecodeClampedDate[];
extern u8 target_021eff88[];
extern u8 target_021eff8c[];
extern u8 target_021eff90[];
extern u8 target_021eff94[];
extern u8 target_021f00c4[];
extern u8 target_021f00c8[];
extern u8 target_021f00cc[];
extern u8 DragEditorTimelineCursor[];
extern u8 target_021f00d4[];
extern u8 target_021f04a8[];
extern u8 target_021f04b0[];
extern u8 target_021f04b8[];
extern u8 target_021f04c4[];
extern u8 target_021f04e0[];
extern u8 target_021f0520[];
extern u8 target_021f0540[];
extern u8 target_021f0584[];
extern u8 target_021f05d0[];
extern u8 target_021f111c[];
extern u8 target_021f122c[];
extern u8 target_021f12c8[];
extern u8 target_021f17a8[];
extern u8 target_021f17b4[];
extern u8 target_021f17c4[];
extern u8 target_021f17d4[];
extern u8 target_021f17e8[];
extern u8 target_021f17f8[];
extern u8 target_021f1808[];
extern u8 target_021f1818[];
extern u8 target_021f1828[];
extern u8 target_021f1838[];
extern u8 target_021f184c[];
extern u8 target_021f185c[];
extern u8 target_021f186c[];
extern u8 target_021f1880[];
extern u8 target_021f1890[];
extern u8 target_021f18a0[];
extern u8 target_021f2df0[];
extern u8 target_021fef20[];
extern u8 target_0221a378[];
extern u8 target_0221a810[];
extern u8 target_0221abb4[];
extern u8 target_0221bd2c[];
extern u8 target_0221c9f0[];
extern u8 target_0221cb38[];
extern u8 target_0221cf0c[];
extern u8 target_0221d488[];
extern u8 target_0221fcd4[];
extern u8 target_0222018c[];
extern void * DestructImageBuffer();
extern void * target_01ff81fc_a1(struct Data_DestructImageBuffer_arg0 *);
extern void * DestructImageBufferC();
extern void * target_02008c44_a1(struct Data_DestructImageBufferC_arg0 *);
extern void InitCanvasSurface(struct Data_InitCanvasSurface_arg0 *, s32, u32);
extern void ReleaseImageBuffer(struct Data_ReleaseImageBuffer_arg0 *);
extern void FillBufferRange(struct Data_FillBufferRange_arg0 *, s32);
extern void CopyTilesWithDefault(struct Data_CopyTilesWithDefault_arg0 *, s32, s32);
extern void OperatorDelete_02002878(void);
extern void ApplySpriteIfEnabled(s32, s32);
extern void PlaySoundEffect(void);
extern void PlaySoundEffectAlt(void);
extern void LoadSceneResourceDefault(struct Data_LoadSceneResourceDefault_arg0 *, M2C_UNK *, s32);
extern void LoadCharacterGraphicsFile(s32, s32, s32, s32);
extern void LoadSceneBackgroundCharData(s32, struct Data_LoadSceneBackgroundCharData_arg1 *, s32, s32);
extern void SetSceneLayerParams(struct Data_SetSceneLayerParams_arg0 *, s16, s32);
extern void ReleaseTileBuffer(struct Data_ReleaseTileBuffer_arg0 *);
extern void FillTilemapRange(struct Data_FillTilemapRange_arg0 *, u16);
extern void FillTileRect_02008ec0(struct Data_FillTileRect_02008ec0_arg0 *, s32, s32, u32, u32, s32);
extern void LoadTileResourceAt(struct Data_LoadTileResourceAt_arg0 *, s32, struct Data_LoadTileResourceAt_arg2 *);
extern void CopyTilemapRectangle(struct Data_CopyTilemapRectangle_arg0 *, s32, s32, u32, u32, void *, s32, s32);
extern void LoadScreenTilemap(struct Data_LoadScreenTilemap_arg0 *, M2C_UNK *, s32, s32);
extern void SetSpriteAnimationIndex(struct Data_SetSpriteAnimationIndex_arg0 *, s16);
extern void SetAnimationIfChanged(struct Data_SetAnimationIfChanged_arg0 *, s32);
extern void LoadSceneResourceFile(struct Data_LoadSceneResourceFile_arg0 *, s32, s32, s32, u8);
extern void LoadSceneResourceMemory(struct Data_LoadSceneResourceMemory_arg0 *, s32, struct Data_LoadSceneResourceMemory_arg2 *, s32, u8);
extern void LoadMessageBank(M2C_UNK *, s32);
extern void FreeResourceSlot(M2C_UNK *, s32);
extern void StartWidgetMotionDefault();
extern void target_0200d75c_a6(struct Data_StartWidgetMotionDefault_arg0 *, u8, s32, s32, s32, s32);
extern void StartWidgetMotion(struct Data_StartWidgetMotion_arg0 *, u8, u8, s32, s32, s32, s32);
extern void PushAnimationKeyframe(struct Data_PushAnimationKeyframe_arg0 *, u16, s16, s16, s16, u8, u8, s16);
extern void UpdateAnimationTimer(struct Data_UpdateAnimationTimer_arg0 *);
extern void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
extern void AttachChildToVector_02010eb0(struct Data_AttachChildToVector_02010eb0_arg0 *, void *);
extern void SetSpriteAnimParams(struct Data_SetSpriteAnimParams_arg0 *, s32, s32, s32);
extern void BuildTextGlyphs(struct Data_BuildTextGlyphs_arg0_field0 **, s32, s32, s16, s32, s32, s32, s32, s32, s8 *, s32, void *, s32, s32, s32);
extern void DestroyArray(void *, s32, s32, void *);
extern void ReleaseScenePanelResources(struct Data_func_ov024_021eed68_arg0 *);
extern void UpdateResultsSpriteAnimation(struct Data_func_ov024_021eef68_arg0 *, s32);
extern void SelectPrimaryResource(void *, s32);
extern void SelectLowerBackgroundLayer(void *, s32);
extern void SetPrimarySceneVariant(struct Data_func_ov024_021ef200_arg0 *, s32);
extern void UpdateLowerBackgroundLayer(struct Data_func_ov024_021ef2e0_arg0 *, s32);
extern void SelectPrimaryEntry(void *, s32);
extern void SelectSecondaryEntry(void *, s32);
extern void LoadTileResourcePairMain(struct Data_func_ov024_021ef4d0_arg0 *, s32);
extern void LoadTileResourcePairSub(struct Data_func_ov024_021ef564_arg0 *, s32);
extern void UpdateSceneScrollOffset_021ef5f8(struct Data_func_ov024_021ef5f8_arg0 *, s32);
extern void SetScenePanelVisibility(struct Data_func_ov024_021ef674_arg0 *, s32);
extern void SetSceneActorPairPosition(u32, u32);
extern void SetPanelSpriteYPositions(void *, u16);
extern void SetFourSpriteAnimations(struct Data_func_ov024_021ef7e8_arg0 *, s32, s32);

void InitMicrogameSceneDisplay_021e8e14(struct Data_func_ov024_021e8e14_arg0 *arg0)

{
  uint uVar1;
  uint *puVar2;
  int iVar3;
  
  LoadTwoResources(((u32)target_021f17a8));
  { int index0 = 0;
  do {
    LoadCanvasCharFileWithFormat((struct Data_LoadCanvasCharFileWithFormat_arg0 *)(arg0->padding_42d50 + index0 * 0x28 + 0x1a18),
                  *(int **)(index0 * 4 + ((u32)target_021f04c4)),0,0);
    index0 = index0 + 1;
  } while (index0 < 7); }
  InitCanvasSurface((struct Data_InitCanvasSurface_arg0 *)(arg0->padding_42328 + 4),1,1);
  FillBufferRange((struct Data_FillBufferRange_arg0 *)(arg0->padding_42328 + 4),0);
  { int index0 = 0;
  do {
    LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0->padding_42354 + index0 * 0x14),
                  *(int **)(index0 * 4 + ((u32)target_021f12c8)),0,0);
    index0 = index0 + 1;
  } while (index0 < 0x33); }
  { int index0 = 0;
  do {
    LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0->padding_42354 + index0 * 0x14 + 0x3fc),
                  *(int **)(index0 * 4 + ((u32)target_021f122c)),0,0);
    index0 = index0 + 1;
  } while (index0 < 0x27); }
  { int index0 = 0;
  do {
    LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0->padding_42354 + index0 * 0x14 + 0x708),
                  *(int **)(index0 * 4 + ((u32)target_021f0520)),0,0);
    index0 = index0 + 1;
  } while (index0 < 8); }
  { int index0 = 0;
  do {
    LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0->padding_42354 + index0 * 0x14 + 0x7a8),
                  *(int **)(index0 * 4 + ((u32)target_021f0584)),0,0);
    index0 = index0 + 1;
  } while (index0 < 9); }
  { int index0 = 0;
  do {
    LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0->padding_42354 + index0 * 0x14 + 0x85c),
                  *(int **)(index0 * 4 + ((u32)target_021f04a8)),0,0);
    index0 = index0 + 1;
  } while (index0 < 2); }
  { int index0 = 0;
  do {
    LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0->padding_42354 + index0 * 0x14 + 0x884),
                  *(int **)(index0 * 4 + ((u32)target_021f0540)),0,0);
    index0 = index0 + 1;
  } while (index0 < 8); }
  { int index0 = 0;
  do {
    LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0->padding_42354 + index0 * 0x14 + 0x924),
                  *(int **)(index0 * 4 + ((u32)target_021f04b0)),0,0);
    index0 = index0 + 1;
  } while (index0 < 2); }
  { int index0 = 0;
  do {
    LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0->padding_42354 + index0 * 0x14 + 0x94c),
                  *(int **)(index0 * 4 + ((u32)target_021f04e0)),0,0);
    index0 = index0 + 1;
  } while (index0 < 8); }
  LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0->padding_42354 + 0x9ec),(int *)((u32)target_021f17b4),0,0);
  LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0->padding_42d50 + 4),(int *)((u32)target_021f17c4),0,0);
  LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0->padding_42d50 + 0x1b30),(int *)((u32)target_021f17d4),0,0);
  { int index0 = 0;
  do {
    LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + index0 * 0x14 + 4),
                  *(int **)(index0 * 4 + ((u32)target_021f05d0)),0,0);
    index0 = index0 + 1;
  } while (index0 < 0xd); }
  CopyTilesWithDefault((struct Data_CopyTilesWithDefault_arg0 *)(arg0->padding_42328 + 4),0x27,0);
  FillTilemapRange((struct Data_FillTilemapRange_arg0 *)((u32)target_021a0b5c),0);
  if (arg0->field_422ec != 0) {
    FreeHeapLocked(arg0->field_422ec);
    arg0->field_422ec = 0;
  }
  if (arg0->field_422f0 != 0) {
    FreeHeapLocked(arg0->field_422f0);
    arg0->field_422f0 = 0;
  }
  uVar1 = LoadAndRegisterPaletteFile((int)&arg0->field_422f4,((u32)target_021f17e8),0);
  arg0->field_422ec = uVar1;
  uVar1 = LoadAndRegisterTextureFile((int)arg0->padding_422f8,((u32)target_021f17f8),0);
  arg0->field_422f0 = uVar1;
  if (arg0->field_422fc != 0) {
    FreeHeapLocked(arg0->field_422fc);
    arg0->field_422fc = 0;
  }
  if (arg0->field_42300 != 0) {
    FreeHeapLocked(arg0->field_42300);
    arg0->field_42300 = 0;
  }
  puVar2 = RegisterPaletteFromData(&arg0->field_42304,(struct Data_RegisterPaletteFromData_arg1 *)((u32)target_0221a378),0);
  arg0->field_422fc = (uint)puVar2;
  puVar2 = RegisterTextureFromData(arg0->padding_42308,(struct Data_RegisterTextureFromData_arg1 *)((u32)target_0221a810),0);
  arg0->field_42300 = (uint)puVar2;
  if (arg0->field_4230c != 0) {
    FreeHeapLocked(arg0->field_4230c);
    arg0->field_4230c = 0;
  }
  if (arg0->field_42310 != 0) {
    FreeHeapLocked(arg0->field_42310);
    arg0->field_42310 = 0;
  }
  puVar2 = RegisterPaletteFromData(&arg0->field_42314,(struct Data_RegisterPaletteFromData_arg1 *)((u32)target_0221abb4),0);
  arg0->field_4230c = (uint)puVar2;
  puVar2 = RegisterTextureFromData(arg0->padding_42318,(struct Data_RegisterTextureFromData_arg1 *)((u32)target_0221bd2c),0);
  arg0->field_42310 = (uint)puVar2;
  if (arg0->field_4231c != 0) {
    FreeHeapLocked(arg0->field_4231c);
    arg0->field_4231c = 0;
  }
  if (arg0->field_42320 != 0) {
    FreeHeapLocked(arg0->field_42320);
    arg0->field_42320 = 0;
  }
  puVar2 = RegisterPaletteFromData(&arg0->field_42324,(struct Data_RegisterPaletteFromData_arg1 *)((u32)target_0221fcd4),0);
  arg0->field_4231c = (uint)puVar2;
  puVar2 = RegisterTextureFromData(arg0->padding_42328,(struct Data_RegisterTextureFromData_arg1 *)((u32)target_0222018c),0);
  arg0->field_42320 = (uint)puVar2;
  CheckFileExistsWhenIdle((struct Data_CheckFileExistsWhenIdle_arg0 *)((u32)target_020ca010),0x38);
  return;
}
