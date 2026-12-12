/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RenderTextInputCanvas main_0203c5c4_usa_ast
#define IsBlankChar target_0203ce5c_a2
#define InitCanvasSurface target_01ff82f0_a3
#define FillBufferRange target_01ff8398_a2
#define DrawGlyph target_0203c3c8_a8
#define SetSelectedEntrySprite target_0203c8e4_a2
#define ConstructVirtualBaseWithVtt target_02002090_a2
#define DestructWidgetList_02011b80 target_02011b80_a1
#define DestructWidgetList_02012908 target_02012908_a1
#define DestroyWidgetPanelMembers target_02043f0c_a1
#define CountUtf8Characters target_02001174_a1
#define GetUtf8SequenceLength target_020011ec_a1
#define LoadTwoResources target_0200136c_a1
#define FlushAndDmaCopy target_02002b00_a5
#define DestroySoundHandle target_02005b70_a1
#define GetGraphicsTileBase target_02008ac0_a1
#define GetSpriteTileNumber target_0200aa84_a1
#define LoadAndRegisterPaletteFile target_0200b288_a3
#define LoadAndRegisterTextureFile target_0200b360_a3
#define CountTextCharacters target_0200b4f0_a1
#define GetTextMaxLineWidth target_0200b738_a3
#define CountTextLines target_0200b788_a3
#define DestroyMemberAt20 target_0200cd04_a1
#define DestructWidget_02012898 target_02012898_a1
#define DestroySceneWidgetResources target_02035ad4_a1
#define ConvertMessageCharacter_0203cb10 target_0203cb10_a1
#define ConvertMessageCharacter_0203cba8 target_0203cba8_a1
#define ValidateTextEditorLines target_0203cd60_a1
#define IsCharNull3 target_0203ce38_a2
#define IsUtf8Char309B target_0203ceb8_a2
#define IsUtf8Char309C target_0203cedc_a2
#define DynamicCast target_020b6384_a4
#define NNS_G2dFontGetCharWidthsFromIndex target_0208a060_a2
#define NNS_G2dFontFindGlyphIndex target_0208a018_a2
#define _s32_div_f target_020b3f68_a2
#define NNSi_G2dGetTextDirection target_02037360_a1
#define DestructImageBuffer target_01ff81fc_a1
#define DestructImageBufferC target_02008c44_a1
#define DestructTextLabel target_0204364c_a1
#define G2_GetBG1CharPtr target_02091228_a0
#define G2_GetBG2CharPtr target_0209127c_a0
#define ConstructImageBuffer target_01ff81c4_a1
#define CopyClampedBufferRange target_01ff8488_a5
#define DrawGlyphWithDefault target_01ff8724_a3
#define CopyTilesWithDefault target_01ff87cc_a3
#define SetCanvasPixel target_01ff89bc_a4
#define OperatorDelete_02002878 target_02002878_a0
#define PlaySoundEffect target_02005ba4_a0
#define LoadCharacterGraphicsFile target_020088e0_a4
#define FillTilemapRange target_02008e20_a2
#define CopyTilemapRectangle target_0200906c_a8
#define FillTileRectRange target_02009578_a6
#define FillTilemapSequence target_02009770_a6
#define SetSpriteAnimationIndex target_0200aa2c_a2
#define LoadSceneCharResource target_0200aff0_a4
#define StartWidgetMotionDefault target_0200d75c_a6
#define StartWidgetMotion target_0200d78c_a7
#define UpdateAnimationTimer target_0200d814_a1
#define SetControlVisibility target_0200ea20_a2
#define SaveWidgetPositionAndReset target_0200ee98_a1
#define MoveWidgetToAbsolutePositionAlt target_0200f084_a5
#define SetKeyboardOffsetX target_0200f790_a2
#define SetKeyboardOffsetY target_0200f7ac_a2
#define SetBgScrollYAlt target_0200f7c8_a2
#define AttachChildToVector_02010eb0 target_02010eb0_a2
#define SetSpriteAnimParams target_020118bc_a4
#define SetRect_0203734c target_0203734c_a5
#define DrawPromptWindowText target_02037ebc_a7
#define ConfigurePromptWindow_020383e8 target_020383e8_a14
#define SetSelectionPromptLayout target_02038880_a17
#define InitTextEditor target_0203b250_a5
#define ReleaseWidgetBuffers target_0203b2e8_a1
#define DrawTextEditorObjectLabel target_0203c1b8_a1
#define RenderObjectKindLabel target_0203c304_a3
#define RefreshTextEditorLines target_0203c970_a1
#define GetObjectKindLabelText target_0203cccc_a1
#define DrawTextDefaultFont target_0208b098_a5
#define NNS_G2dCharCanvasInitForOBJ1D target_0208b0c4_a5
#define NNSi_G2dTextCanvasDrawText target_0208b7c8_a8
#define MemCopy32 target_020955c4_a3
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
struct Data_ConstructImageBuffer_arg0 {
    u32 field_0;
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
struct Data_CopyClampedBufferRange_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u32 field_8;
};
struct Data_DrawGlyphWithDefault_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u32 field_8;
};
struct Data_CopyTilesWithDefault_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u32 field_8;
};
struct Data_SetCanvasPixel_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[4];
    u32 field_c;
    u8 padding_10[4];
    u16 field_14;
    u8 padding_16[2];
    s32 field_18;
    s32 field_1c;
    s32 field_20;
    s32 field_24;
};
struct Data_ConstructVirtualBaseWithVtt_arg1 {
    u32 field_0;
    u32 field_4;
};
struct Data_ConstructVirtualBaseWithVtt_arg0 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_c;
};
struct Data_DestructImageBufferC_arg0 {
    u32 field_0;
    u32 field_4;
};
struct Data_FillTilemapRange_arg0 {
    u8 padding_0[8];
    u16 field_8;
};
struct Data_CopyTilemapRectangle_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[2];
    u16 field_a;
    u16 field_c;
    u16 field_e;
};
struct Data_FillTileRectRange_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[2];
    u16 field_a;
    u16 field_c;
    u16 field_e;
};
struct Data_FillTilemapSequence_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[2];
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
struct Data_GetSpriteTileNumber_arg0 {
    u16 field_0;
    u8 padding_2[22];
    u16 * field_18;
    u32 field_1c;
    u8 padding_20[48];
    u32 field_50;
    u8 padding_54[72];
    u16 field_9c;
};
struct Data_GetTextMaxLineWidth_arg0_field0 {
    u8 padding_0[12];
    u32 field_c;
    u32 field_10;
};
struct Data_GetTextMaxLineWidth_arg0 {
    struct Data_GetTextMaxLineWidth_arg0_field0 * field_0;
    u32 field_4;
};
struct Data_CountTextLines_arg0_field0 {
    u8 padding_0[12];
    u32 field_c;
    u32 field_10;
};
struct Data_CountTextLines_arg0 {
    struct Data_CountTextLines_arg0_field0 * field_0;
    u32 field_4;
};
struct Data_NNS_G2dFontFindGlyphIndex_arg0_field0 {
    u8 padding_0[16];
    u32 field_10;
};
struct Data_NNS_G2dFontGetCharWidthsFromIndex_result {
    s8 field_0;
    u8 field_1;
    s8 field_2;
};
struct Data_NNS_G2dFontGetCharWidthsFromIndex_arg0_field0 {
    u8 padding_0[4];
    s8 field_4;
    u8 field_5;
    s8 field_6;
    u8 padding_7[5];
    u32 field_c;
};
struct Data_DestroyMemberAt20_arg0 {
    u8 padding_0[32];
    u32 field_20;
    u32 field_24;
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
struct Data_SaveWidgetPositionAndReset_arg0 {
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
struct Data_SetKeyboardOffsetX_arg0 {
    u8 padding_0[44];
    u8 field_2c;
    u8 padding_2d[27];
    u32 field_48;
};
struct Data_SetKeyboardOffsetY_arg0 {
    u8 padding_0[44];
    u8 field_2c;
    u8 padding_2d[27];
    u32 field_48;
};
struct Data_SetBgScrollYAlt_arg0 {
    u8 padding_0[44];
    u8 field_2c;
    u8 padding_2d[27];
    u32 field_48;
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
struct Data_DestructWidgetList_02011b80_arg0_field0 {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_DestructWidgetList_02011b80_arg0 {
    struct Data_DestructWidgetList_02011b80_arg0_field0 * field_0;
    u8 padding_4[64];
    u32 field_44;
    u32 field_48;
    u8 padding_4c[116];
    u32 * field_c0;
    u8 padding_c4[4];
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
struct Data_DestructWidgetList_02012908_arg0_field0 {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_DestructWidgetList_02012908_arg0 {
    struct Data_DestructWidgetList_02012908_arg0_field0 * field_0;
    u8 padding_4[64];
    u32 field_44;
    u32 field_48;
    u8 padding_4c[116];
    u32 * field_c0;
    u8 padding_c4[4];
    u32 field_c8;
    u32 field_cc;
};
struct Data_NNS_G2dCharCanvasInitForOBJ1D_arg0 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u8 field_c;
    u8 padding_d[3];
    u32 field_10;
    u32 field_14;
};
struct Data_NNSi_G2dTextCanvasDrawText_arg0_field4_field0 {
    u8 padding_0[1];
    s8 field_1;
};
struct Data_NNSi_G2dTextCanvasDrawText_arg0_field4 {
    struct Data_NNSi_G2dTextCanvasDrawText_arg0_field4_field0 * field_0;
    u32 field_4;
};
struct Data_NNSi_G2dTextCanvasDrawText_arg0 {
    u32 field_0;
    struct Data_NNSi_G2dTextCanvasDrawText_arg0_field4 * field_4;
    u32 field_8;
    u32 field_c;
};
struct Data_DrawTextDefaultFont_arg0 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u8 field_c;
    u8 padding_d[3];
    u32 field_10;
    u32 field_14;
};
struct Data_DestructTextLabel_arg0 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
    u8 padding_14[20];
    u32 field_28;
    u32 field_2c;
    u16 field_30;
    u16 field_32;
    u16 field_34;
    u8 padding_36[50];
    u32 field_68;
    u8 padding_6c[100];
    u32 * field_d0;
};
struct Data_DestroyWidgetPanelMembers_arg0_field0 {
    u8 padding_0[36];
    u32 field_24;
    u8 padding_28[32];
    u32 field_48;
};
struct Data_DestroyWidgetPanelMembers_arg0_field1a8 {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_DestroyWidgetPanelMembers_arg0_field560 {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_DestroyWidgetPanelMembers_arg0_fielda88 {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_DestroyWidgetPanelMembers_arg0_fielde40 {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_DestroyWidgetPanelMembers_arg0 {
    struct Data_DestroyWidgetPanelMembers_arg0_field0 * field_0;
    u8 padding_4[196];
    u32 field_c8;
    u32 field_cc;
    u8 padding_d0[8];
    u32 field_d8;
    u32 field_dc;
    u32 field_e0;
    u32 field_e4;
    u32 field_e8;
    u8 padding_ec[20];
    u32 field_100;
    u32 field_104;
    u32 field_108;
    u32 field_10c;
    u32 field_110;
    u8 padding_114[20];
    u32 field_128;
    u32 field_12c;
    u32 field_130;
    u32 field_134;
    u32 field_138;
    u8 padding_13c[20];
    u32 field_150;
    u32 field_154;
    u32 field_158;
    u32 field_15c;
    u32 field_160;
    u8 padding_164[60];
    u32 field_1a0;
    u32 field_1a4;
    struct Data_DestroyWidgetPanelMembers_arg0_field1a8 * field_1a8;
    u8 padding_1ac[196];
    u32 field_270;
    u32 field_274;
    u8 padding_278[744];
    struct Data_DestroyWidgetPanelMembers_arg0_field560 * field_560;
    u8 padding_564[196];
    u32 field_628;
    u32 field_62c;
    u8 padding_630[1112];
    struct Data_DestroyWidgetPanelMembers_arg0_fielda88 * field_a88;
    u8 padding_a8c[196];
    u32 field_b50;
    u32 field_b54;
    u8 padding_b58[744];
    struct Data_DestroyWidgetPanelMembers_arg0_fielde40 * field_e40;
    u8 padding_e44[196];
    u32 field_f08;
    u32 field_f0c;
    u8 padding_f10[1156];
    u32 field_1394;
};
struct Data_SetRect_0203734c_arg0 {
    u32 field_0;
    u8 padding_4[8];
    u32 field_c;
};
struct Data_NNSi_G2dGetTextDirection_arg0_field0_field8 {
    u8 padding_0[7];
    u8 field_7;
};
struct Data_NNSi_G2dGetTextDirection_arg0_field0 {
    u8 padding_0[8];
    struct Data_NNSi_G2dGetTextDirection_arg0_field0_field8 * field_8;
};
struct Data_func_02039324_arg0_field23b4 {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_func_02039324_arg0 {
    u8 padding_0[3624];
    s16 field_e28;
    s16 field_e2a;
    u8 padding_e2c[12];
    u32 field_e38;
    u32 field_e3c;
    u8 padding_e40[8];
    u16 field_e48;
    u8 padding_e4a[2];
    s16 field_e4c;
    s16 field_e4e;
    u16 field_e50;
    u8 padding_e52[2];
    u8 field_e54;
    u8 padding_e55[7];
    u32 field_e5c;
    u8 padding_e60[5344];
    u32 field_2340;
    u32 field_2344;
    u8 padding_2348[108];
    struct Data_func_02039324_arg0_field23b4 * field_23b4;
    u8 padding_23b8[16];
    u32 field_23c8;
    u32 field_23cc;
    u32 field_23d0;
    u32 field_23d4;
    u8 padding_23d8[4];
    u32 field_23dc;
    u32 field_23e0;
    u8 field_23e4;
    u8 field_23e5;
};
struct Data_func_0203956c_arg0 {
    u8 padding_0[3624];
    s16 field_e28;
    s16 field_e2a;
    u8 padding_e2c[12];
    u32 field_e38;
    u32 field_e3c;
    u8 padding_e40[8];
    u16 field_e48;
    u8 padding_e4a[2];
    s16 field_e4c;
    s16 field_e4e;
    u16 field_e50;
    u8 padding_e52[2];
    u8 field_e54;
    u8 padding_e55[7];
    u32 field_e5c;
    u8 padding_e60[88];
    u32 field_eb8;
    u32 field_ebc;
    u8 padding_ec0[8];
    u32 field_ec8;
    u32 field_ecc;
    u8 padding_ed0[5384];
    u32 field_23d8;
};
struct Data_func_02038290_arg0 {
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
struct Data_func_02038340_arg0 {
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
struct Data_ConfigurePromptWindow_020383e8_arg0 {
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
struct Data_func_02038514_arg0 {
    u8 padding_0[316];
    u16 field_13c;
    u16 field_13e;
    u8 padding_140[4];
    u32 field_144;
    u16 field_148;
    u8 padding_14a[2];
    u32 field_14c;
    u32 field_150;
    u8 padding_154[4];
    u32 field_158;
    u32 field_15c;
    u8 padding_160[24];
    u32 field_178;
    u32 field_17c;
    u32 field_180;
    u32 field_184;
    u8 padding_188[8];
    u32 field_190;
    s16 field_194;
    u8 padding_196[18];
    u32 field_1a8;
    u8 padding_1ac[16];
    u8 field_1bc;
    u8 field_1bd;
    u8 padding_1be[58];
    u32 field_1f8;
    u32 field_1fc;
};
struct Data_func_02038600_arg0 {
    u8 padding_0[316];
    u16 field_13c;
    u16 field_13e;
    u8 padding_140[4];
    u32 field_144;
    u16 field_148;
    u8 padding_14a[2];
    u32 field_14c;
    u32 field_150;
    u8 padding_154[4];
    u32 field_158;
    u32 field_15c;
    u8 padding_160[24];
    u32 field_178;
    u32 field_17c;
    u32 field_180;
    u32 field_184;
    u8 padding_188[8];
    u32 field_190;
    s16 field_194;
    u8 padding_196[18];
    u32 field_1a8;
    u8 padding_1ac[16];
    u8 field_1bc;
    u8 field_1bd;
    u8 padding_1be[58];
    u32 field_1f8;
    u32 field_1fc;
};
struct Data_func_020386ec_arg0 {
    u8 padding_0[316];
    u16 field_13c;
    u16 field_13e;
    u8 padding_140[4];
    u32 field_144;
    u16 field_148;
    u8 padding_14a[2];
    u32 field_14c;
    u32 field_150;
    u8 padding_154[4];
    u32 field_158;
    u32 field_15c;
    u8 padding_160[24];
    u32 field_178;
    u32 field_17c;
    u32 field_180;
    u32 field_184;
    u8 padding_188[8];
    u32 field_190;
    s16 field_194;
    u8 padding_196[18];
    u32 field_1a8;
    u8 padding_1ac[16];
    u8 field_1bc;
    u8 field_1bd;
    u8 padding_1be[58];
    u32 field_1f8;
    u32 field_1fc;
};
struct Data_SetSelectionPromptLayout_arg0 {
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
struct Data_func_020388fc_arg0 {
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
struct Data_func_02038bbc_arg1 {
    u8 padding_0[4];
    u32 field_4;
    u32 field_8;
};
struct Data_func_02038e58_arg0 {
    u8 padding_0[256];
    u32 * field_100;
    u32 field_104;
    u32 field_108;
    u8 padding_10c[3156];
    s16 field_d60;
    s16 field_d62;
    u8 padding_d64[20];
    u8 field_d78;
    u8 padding_d79[11];
    s16 field_d84;
    s16 field_d86;
    u8 padding_d88[12];
    u32 field_d94;
    u8 padding_d98[12];
    u32 field_da4;
    u32 field_da8;
    u32 field_dac;
    u8 padding_db0[120];
    u16 field_e28;
    u16 field_e2a;
    u8 padding_e2c[64];
    u32 field_e6c;
    u32 field_e70;
    u32 field_e74;
    u8 padding_e78[64];
    u32 field_eb8;
    u32 field_ebc;
    u8 padding_ec0[8];
    u32 field_ec8;
    u32 field_ecc;
    u8 padding_ed0[5232];
    u32 field_2340;
    u32 field_2344;
    u32 field_2348;
    u32 field_234c;
    u16 field_2350;
    u8 padding_2352[2];
    u32 field_2354;
    u32 field_2358;
    u32 field_235c;
    u32 field_2360;
    u8 padding_2364[4];
    u32 field_2368;
    u32 field_236c;
    u32 field_2370;
    u32 field_2374;
    u16 field_2378;
    u8 padding_237a[2];
    u32 field_237c;
    u32 field_2380;
    u32 field_2384;
    u32 field_2388;
    u8 padding_238c[20];
    u32 field_23a0;
    u32 field_23a4;
    u32 field_23a8;
    u8 field_23ac;
    u8 padding_23ad[3];
    u32 field_23b0;
    u32 field_23b4;
    u32 field_23b8;
    u8 padding_23bc[8];
    u32 field_23c4;
    u8 padding_23c8[8];
    u32 field_23d0;
    u8 padding_23d4[17];
    u8 field_23e5;
};
struct Data_func_02039864_arg0 {
    u8 padding_0[3624];
    s16 field_e28;
    s16 field_e2a;
    u8 padding_e2c[12];
    u32 field_e38;
    u32 field_e3c;
    u8 padding_e40[8];
    u16 field_e48;
    u8 padding_e4a[2];
    s16 field_e4c;
    s16 field_e4e;
    u16 field_e50;
    u8 padding_e52[2];
    u8 field_e54;
    u8 padding_e55[7];
    u32 field_e5c;
    u8 padding_e60[104];
    u32 field_ec8;
    u32 field_ecc;
};
struct Data_func_02039a64_arg1 {
    u8 padding_0[272];
    u8 field_110;
};
struct Data_func_02039bd8_arg0 {
    u8 padding_0[200];
    u16 field_c8;
    u8 padding_ca[22];
    u16 * field_e0;
    u32 field_e4;
    u8 padding_e8[48];
    u32 field_118;
    u8 padding_11c[72];
    u16 field_164;
    u8 padding_166[6];
    s16 field_16c;
};
struct Data_func_02039bd8_arg3 {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_func_0203a394_arg0 {
    u8 padding_0[88];
    u32 field_58;
    u8 padding_5c[88];
    u32 field_b4;
    s32 field_b8;
    u8 padding_bc[180];
    u32 field_170;
};
struct Data_func_0203ac8c_arg0_field0 {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_func_0203ac8c_arg0_field77e4 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_0203ac8c_arg0_fieldad14 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_0203ac8c_arg0_fieldae84 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_0203ac8c_arg0_fieldaff4 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_0203ac8c_arg0_fieldb164 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_0203ac8c_arg0_fieldb2d4 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_0203ac8c_arg0_fieldb444 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_0203ac8c_arg0 {
    struct Data_func_0203ac8c_arg0_field0 * field_0;
    u8 padding_4[196];
    u32 * field_c8;
    u32 field_cc;
    u32 field_d0;
    u8 padding_d4[4];
    u32 field_d8;
    u32 field_dc;
    u32 field_e0;
    u32 field_e4;
    u8 padding_e8[4];
    u32 field_ec;
    u32 field_f0;
    u32 field_f4;
    u32 field_f8;
    u16 field_fc;
    u8 padding_fe[2];
    u32 field_100;
    u32 field_104;
    u32 field_108;
    u32 field_10c;
    u8 padding_110[4];
    u32 field_114;
    u32 field_118;
    u32 field_11c;
    u32 field_120;
    u16 field_124;
    u8 padding_126[2];
    u32 field_128;
    u32 field_12c;
    u32 field_130;
    u32 field_134;
    u8 padding_138[30172];
    u16 field_7714;
    u16 field_7716;
    u8 padding_7718[2];
    u16 field_771a;
    u16 field_771c;
    u8 padding_771e[58];
    u32 field_7758;
    u8 padding_775c[16];
    u32 field_776c;
    u32 field_7770;
    u8 padding_7774[108];
    u32 field_77e0;
    struct Data_func_0203ac8c_arg0_field77e4 * field_77e4;
    u8 padding_77e8[12];
    u32 field_77f4;
    u8 padding_77f8[72];
    s16 field_7840;
    u8 padding_7842[34];
    u16 field_7864;
    u8 padding_7866[13278];
    u16 field_ac44;
    u16 field_ac46;
    u8 padding_ac48[2];
    u16 field_ac4a;
    u16 field_ac4c;
    u8 padding_ac4e[14];
    u8 field_ac5c;
    u8 padding_ac5d[43];
    u32 field_ac88;
    u8 padding_ac8c[16];
    u32 field_ac9c;
    u32 field_aca0;
    u8 padding_aca4[108];
    u32 field_ad10;
    struct Data_func_0203ac8c_arg0_fieldad14 * field_ad14;
    u8 padding_ad18[12];
    u32 field_ad24;
    u8 padding_ad28[72];
    s16 field_ad70;
    u8 padding_ad72[34];
    u16 field_ad94;
    u8 padding_ad96[30];
    u16 field_adb4;
    u16 field_adb6;
    u8 padding_adb8[2];
    u16 field_adba;
    u16 field_adbc;
    u8 padding_adbe[14];
    u8 field_adcc;
    u8 padding_adcd[43];
    u32 field_adf8;
    u8 padding_adfc[16];
    u32 field_ae0c;
    u32 field_ae10;
    u8 padding_ae14[108];
    u32 field_ae80;
    struct Data_func_0203ac8c_arg0_fieldae84 * field_ae84;
    u8 padding_ae88[12];
    u32 field_ae94;
    u8 padding_ae98[72];
    s16 field_aee0;
    u8 padding_aee2[34];
    u16 field_af04;
    u8 padding_af06[30];
    u16 field_af24;
    u16 field_af26;
    u8 padding_af28[2];
    u16 field_af2a;
    u16 field_af2c;
    u8 padding_af2e[2];
    u8 field_af30;
    u8 field_af31;
    u8 padding_af32[10];
    u8 field_af3c;
    u8 padding_af3d[43];
    u32 field_af68;
    u8 padding_af6c[16];
    u32 field_af7c;
    u32 field_af80;
    u8 padding_af84[108];
    u32 field_aff0;
    struct Data_func_0203ac8c_arg0_fieldaff4 * field_aff4;
    u8 padding_aff8[12];
    u32 field_b004;
    u8 padding_b008[72];
    s16 field_b050;
    u8 padding_b052[34];
    u16 field_b074;
    u8 padding_b076[30];
    u16 field_b094;
    u16 field_b096;
    u8 padding_b098[200];
    u32 field_b160;
    struct Data_func_0203ac8c_arg0_fieldb164 * field_b164;
    u8 padding_b168[12];
    u32 field_b174;
    u8 padding_b178[72];
    s16 field_b1c0;
    u8 padding_b1c2[34];
    u16 field_b1e4;
    u8 padding_b1e6[210];
    u16 field_b2b8;
    u8 padding_b2ba[22];
    u16 * field_b2d0;
    struct Data_func_0203ac8c_arg0_fieldb2d4 * field_b2d4;
    u8 padding_b2d8[12];
    u32 field_b2e4;
    u8 padding_b2e8[32];
    u32 field_b308;
    u8 padding_b30c[36];
    s16 field_b330;
    u8 padding_b332[34];
    u16 field_b354;
    u8 padding_b356[210];
    u16 field_b428;
    u8 padding_b42a[22];
    u16 * field_b440;
    struct Data_func_0203ac8c_arg0_fieldb444 * field_b444;
    u8 padding_b448[12];
    u32 field_b454;
    u8 padding_b458[32];
    u32 field_b478;
    u8 padding_b47c[36];
    s16 field_b4a0;
    u8 padding_b4a2[34];
    u16 field_b4c4;
    u8 padding_b4c6[10];
    u32 field_b4d0;
    u32 field_b4d4;
    s32 field_b4d8;
    u32 field_b4dc;
    u8 padding_b4e0[108];
    u8 field_b54c;
    u8 padding_b54d[215];
    u8 field_b624;
    u8 field_b625;
    u8 field_b626;
    u8 padding_b627[1];
    s16 field_b628;
    s16 field_b62a;
    u8 field_b62c;
};
struct Data_InitTextEditor_arg0 {
    u8 padding_0[236];
    u32 field_ec;
    u32 field_f0;
    u8 padding_f4[32];
    u32 field_114;
    u32 field_118;
    u8 padding_11c[30200];
    u16 field_7714;
    u16 field_7716;
    u8 padding_7718[13636];
    u8 field_ac5c;
    u8 padding_ac5d[723];
    u8 field_af30;
    u8 padding_af31[1439];
    u32 field_b4d0;
    u32 field_b4d4;
    s32 field_b4d8;
    u32 field_b4dc;
    u8 padding_b4e0[108];
    u8 field_b54c;
    u8 padding_b54d[217];
    u8 field_b626;
    u8 padding_b627[5];
    u8 field_b62c;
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
struct Data_func_0203b3d0_arg0 {
    u8 padding_0[46296];
    s32 field_b4d8;
    u8 padding_b4dc[330];
    u8 field_b626;
};
struct Data_func_0203b55c_arg0 {
    u8 padding_0[46296];
    s32 field_b4d8;
    u8 padding_b4dc[330];
    u8 field_b626;
};
struct Data_func_0203b6f4_arg1 {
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
    u8 padding_4c[88];
    u32 field_a4;
    u32 field_a8;
    u8 padding_ac[16];
    u8 field_bc;
};
struct Data_func_0203b6f4_arg0 {
    u8 padding_0[88];
    u32 field_58;
    u8 padding_5c[144];
    u32 field_ec;
    u32 field_f0;
    u8 padding_f4[32];
    u32 field_114;
    u32 field_118;
    u8 padding_11c[43840];
    u8 field_ac5c;
    u8 padding_ac5d[723];
    u8 field_af30;
    u8 padding_af31[1439];
    u32 field_b4d0;
    u32 field_b4d4;
    s32 field_b4d8;
    s32 field_b4dc;
    u8 padding_b4e0[108];
    u8 field_b54c;
    u8 padding_b54d[217];
    u8 field_b626;
    u8 padding_b627[5];
    u8 field_b62c;
    u8 padding_b62d[19];
    u32 field_b640;
    s32 field_b644;
};
struct Data_DrawTextEditorObjectLabel_arg0 {
    u8 padding_0[236];
    u32 field_ec;
    u32 field_f0;
    u8 padding_f4[32];
    u32 field_114;
    u32 field_118;
    u8 padding_11c[46004];
    u32 field_b4d0;
    u32 field_b4d4;
    u8 padding_b4d8[340];
    u8 field_b62c;
};
struct Data_RenderObjectKindLabel_arg0 {
    u8 padding_0[236];
    u32 field_ec;
    u32 field_f0;
    u8 padding_f4[32];
    u32 field_114;
    u32 field_118;
    u8 padding_11c[46004];
    u32 field_b4d0;
    u32 field_b4d4;
    u8 padding_b4d8[340];
    u8 field_b62c;
};
struct Data_DrawGlyph_arg0 {
    u8 padding_0[236];
    u32 field_ec;
    u32 field_f0;
    u8 padding_f4[32];
    u32 field_114;
    u32 field_118;
};
struct Data_DrawGlyph_arg1 {
    u8 padding_0[200];
    u16 field_c8;
    u8 padding_ca[22];
    u16 * field_e0;
    u32 field_e4;
    u8 padding_e8[48];
    u32 field_118;
    u8 padding_11c[72];
    u16 field_164;
};
struct Data_RenderTextInputCanvas_arg0 {
    u8 padding_0[236];
    u32 field_ec;
    u32 field_f0;
    u8 padding_f4[32];
    u32 field_114;
    u32 field_118;
    u8 padding_11c[46012];
    s32 field_b4d8;
    u32 field_b4dc;
};
struct Data_func_0203c69c_arg0 {
    u8 padding_0[46296];
    s32 field_b4d8;
};
struct Data_func_0203c7e0_arg0 {
    u8 padding_0[46288];
    u32 field_b4d0;
    u8 padding_b4d4[4];
    s32 field_b4d8;
};
struct Data_SetSelectedEntrySprite_arg0 {
    u8 padding_0[45204];
    u16 field_b094;
    u16 field_b096;
    u8 padding_b098[1092];
    u32 field_b4dc;
};
struct Data_func_0203c940_arg0 {
    u8 padding_0[30484];
    u16 field_7714;
    u16 field_7716;
    u8 padding_7718[15800];
    u32 field_b4d0;
};
struct Data_RefreshTextEditorLines_arg0 {
    u8 padding_0[44116];
    s32 field_ac54;
    u8 padding_ac58[4];
    u8 field_ac5c;
    u8 padding_ac5d[23];
    void * field_ac74;
    u32 field_ac78;
    u8 padding_ac7c[12];
    u32 field_ac88;
    u8 padding_ac8c[80];
    u32 field_acdc;
    s32 field_ace0;
    u32 field_ace4;
    s32 field_ace8;
    u8 padding_acec[580];
    u8 field_af30;
    u8 padding_af31[1439];
    u32 field_b4d0;
    u8 padding_b4d4[4];
    s32 field_b4d8;
    u8 padding_b4dc[112];
    u8 field_b54c;
    u8 padding_b54d[217];
    u8 field_b626;
};
struct Data_func_0203caa0_arg0 {
    u8 padding_0[46296];
    s32 field_b4d8;
};
struct Data_GetObjectKindLabelText_arg0 {
    u8 padding_0[46288];
    u32 field_b4d0;
    u32 field_b4d4;
    u8 padding_b4d8[340];
    u8 field_b62c;
};
struct Data_ValidateTextEditorLines_arg0 {
    u8 padding_0[46296];
    s32 field_b4d8;
};
struct Data_IsCharNull3_arg1 {
    u8 field_0;
    u8 field_1;
    u8 field_2;
};
struct Data_IsBlankChar_arg1 {
    u8 field_0;
    u8 field_1;
    u8 field_2;
};
struct Data_func_0203ba8c_arg0 {
    u8 padding_0[88];
    u32 field_58;
    u8 padding_5c[144];
    u32 field_ec;
    u32 field_f0;
    u8 padding_f4[32];
    u32 field_114;
    u32 field_118;
    u8 padding_11c[43840];
    u8 field_ac5c;
    u8 padding_ac5d[723];
    u8 field_af30;
    u8 padding_af31[1439];
    u32 field_b4d0;
    u8 padding_b4d4[4];
    s32 field_b4d8;
    s32 field_b4dc;
    u8 padding_b4e0[108];
    u8 field_b54c;
    u8 padding_b54d[217];
    u8 field_b626;
    u8 padding_b627[25];
    u32 field_b640;
    s32 field_b644;
};
struct Data_func_0203c024_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 padding_21[55];
    u32 field_58;
    u8 padding_5c[46537];
    u8 field_b625;
    u8 padding_b626[4];
    s16 field_b62a;
    u8 padding_b62c[12];
    u32 field_b638;
    s32 field_b63c;
};
struct Data_func_0203c0dc_arg0 {
    u8 padding_0[88];
    u32 field_58;
    u8 padding_5c[144];
    u32 field_ec;
    u32 field_f0;
    u8 padding_f4[32];
    u32 field_114;
    u32 field_118;
    u8 padding_11c[43840];
    u8 field_ac5c;
    u8 padding_ac5d[723];
    u8 field_af30;
    u8 padding_af31[1439];
    u32 field_b4d0;
    u8 padding_b4d4[4];
    s32 field_b4d8;
    u32 field_b4dc;
    u8 padding_b4e0[108];
    u8 field_b54c;
    u8 padding_b54d[217];
    u8 field_b626;
    u8 padding_b627[25];
    u32 field_b640;
    s32 field_b644;
    u32 field_b648;
};
extern M2C_UNK ** ConstructVirtualBaseWithVtt(struct Data_ConstructVirtualBaseWithVtt_arg0 *, struct Data_ConstructVirtualBaseWithVtt_arg1 *);
extern M2C_UNK ** DestructWidgetList_02011b80(struct Data_DestructWidgetList_02011b80_arg0 *);
extern M2C_UNK ** DestructWidgetList_02012908(struct Data_DestructWidgetList_02012908_arg0 *);
extern M2C_UNK ** DestroyWidgetPanelMembers(struct Data_DestroyWidgetPanelMembers_arg0 *);
extern s32 CountUtf8Characters(u8 *);
extern s32 GetUtf8SequenceLength(u8 *);
extern s32 LoadTwoResources(s32);
extern s32 FlushAndDmaCopy(s32, s32, s32, s32, s8);
extern s32 DestroySoundHandle(s32);
extern s32 GetGraphicsTileBase(s32);
extern s32 GetSpriteTileNumber(struct Data_GetSpriteTileNumber_arg0 *);
extern s32 LoadAndRegisterPaletteFile(s32, s32, s32);
extern s32 LoadAndRegisterTextureFile(s32, s32, s32);
extern s32 CountTextCharacters(s32);
extern s32 GetTextMaxLineWidth(struct Data_GetTextMaxLineWidth_arg0 *, s32, M2C_UNK *);
extern s32 CountTextLines(struct Data_CountTextLines_arg0 *, s32, s32);
extern s32 DestroyMemberAt20(struct Data_DestroyMemberAt20_arg0 *);
extern s32 DestructWidget_02012898(struct Data_DestructWidget_02012898_arg0 *);
extern s32 DestroySceneWidgetResources(s32);
extern s32 ConvertMessageCharacter_0203cb10(void *);
extern s32 ConvertMessageCharacter_0203cba8(void *);
extern s32 ValidateTextEditorLines(struct Data_ValidateTextEditorLines_arg0 *);
extern s32 IsCharNull3(void *, struct Data_IsCharNull3_arg1 *);
extern s32 IsBlankChar(void *, struct Data_IsBlankChar_arg1 *);
extern s32 IsUtf8Char309B(void *, s32);
extern s32 IsUtf8Char309C(void *, s32);
extern s32 DynamicCast(s32 *, M2C_UNK *, M2C_UNK *, s32);
extern struct Data_NNS_G2dFontGetCharWidthsFromIndex_result * NNS_G2dFontGetCharWidthsFromIndex(struct Data_NNS_G2dFontGetCharWidthsFromIndex_arg0_field0 **, u16);
extern u16 NNS_G2dFontFindGlyphIndex(struct Data_NNS_G2dFontFindGlyphIndex_arg0_field0 **, s32);
extern u64 _s32_div_f(s32, s32);
extern u8 NNSi_G2dGetTextDirection(struct Data_NNSi_G2dGetTextDirection_arg0_field0 **);
extern u8 target_020b7ef8[];
extern u8 target_020b7f0c[];
extern u8 target_020c0544[];
extern u8 target_020c0588[];
extern u8 target_020c1478[];
extern u8 target_020c1a88[];
extern u8 target_020c1ae4[];
extern u8 target_020c1b1c[];
extern u8 target_020c1bc8[];
extern u8 target_020c1bd4[];
extern u8 target_020c1be0[];
extern u8 target_020c1be8[];
extern u8 target_020c1bf0[];
extern u8 target_020c88a4[];
extern u8 target_020c94f4[];
extern u8 target_020c97d8[];
extern u8 target_021a0a38[];
extern u8 target_021a0b34[];
extern u8 target_021a0b48[];
extern u8 target_021a2b3c[];
extern u8 target_021a2c24[];
extern u8 target_021a59d4[];
extern void * DestructImageBuffer(struct Data_DestructImageBuffer_arg0 *);
extern void * DestructImageBufferC(struct Data_DestructImageBufferC_arg0 *);
extern void * DestructTextLabel(struct Data_DestructTextLabel_arg0 *);
extern void * G2_GetBG1CharPtr(void);
extern void * G2_GetBG2CharPtr(void);
extern void ConstructImageBuffer(struct Data_ConstructImageBuffer_arg0 *);
extern void InitCanvasSurface(struct Data_InitCanvasSurface_arg0 *, s32, u32);
extern void FillBufferRange(struct Data_FillBufferRange_arg0 *, s32);
extern void CopyClampedBufferRange(struct Data_CopyClampedBufferRange_arg0 *, s32, s32, s32, s32);
extern void DrawGlyphWithDefault(struct Data_DrawGlyphWithDefault_arg0 *, s32, s32);
extern void CopyTilesWithDefault(struct Data_CopyTilesWithDefault_arg0 *, s32, s32);
extern void SetCanvasPixel(struct Data_SetCanvasPixel_arg0 *, s32, s32, u8);
extern void OperatorDelete_02002878(void);
extern void PlaySoundEffect(void);
extern void LoadCharacterGraphicsFile(s32, s32, s32, s32);
extern void FillTilemapRange(struct Data_FillTilemapRange_arg0 *, u16);
extern void CopyTilemapRectangle(struct Data_CopyTilemapRectangle_arg0 *, s32, s32, u32, u32, void *, s32, s32);
extern void FillTileRectRange(struct Data_FillTileRectRange_arg0 *, u32, u32, s32, s32, s32);
extern void FillTilemapSequence(struct Data_FillTilemapSequence_arg0 *, u32, s32, u16, u32, u32);
extern void SetSpriteAnimationIndex(struct Data_SetSpriteAnimationIndex_arg0 *, s16);
extern void LoadSceneCharResource(s32, s32, s32, s32);
extern void StartWidgetMotionDefault(struct Data_StartWidgetMotionDefault_arg0 *, u8, s32, s32, s32, s32);
extern void StartWidgetMotion(struct Data_StartWidgetMotion_arg0 *, u8, u8, s32, s32, s32, s32);
extern void UpdateAnimationTimer(struct Data_UpdateAnimationTimer_arg0 *);
extern void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
extern void SaveWidgetPositionAndReset(struct Data_SaveWidgetPositionAndReset_arg0 *);
extern void MoveWidgetToAbsolutePositionAlt(struct Data_MoveWidgetToAbsolutePositionAlt_arg0 *, s16, s32, u16, u8);
extern void SetKeyboardOffsetX(struct Data_SetKeyboardOffsetX_arg0 *, s16);
extern void SetKeyboardOffsetY(struct Data_SetKeyboardOffsetY_arg0 *, s32);
extern void SetBgScrollYAlt(struct Data_SetBgScrollYAlt_arg0 *, s32);
extern void AttachChildToVector_02010eb0(struct Data_AttachChildToVector_02010eb0_arg0 *, void *);
extern void SetSpriteAnimParams(struct Data_SetSpriteAnimParams_arg0 *, s32, s32, s32);
extern void SetRect_0203734c(struct Data_SetRect_0203734c_arg0 *, M2C_UNK *, M2C_UNK *, s32, s32);
extern void DrawPromptWindowText(s32, u16, u16, s32, M2C_UNK *, M2C_UNK *, s32);
extern void ConfigurePromptWindow_020383e8(struct Data_ConfigurePromptWindow_020383e8_arg0 *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void SetSelectionPromptLayout(struct Data_SetSelectionPromptLayout_arg0 *, s16, s16, u16, u16, s16, s16, u16, u16, void *, s32, s32, s32, s32, s32, s32, s16);
extern void InitTextEditor(struct Data_InitTextEditor_arg0 *, s32, s32, s32, s32);
extern void ReleaseWidgetBuffers(struct Data_ReleaseWidgetBuffers_arg0 *);
extern void DrawTextEditorObjectLabel(struct Data_DrawTextEditorObjectLabel_arg0 *);
extern void RenderObjectKindLabel(struct Data_RenderObjectKindLabel_arg0 *, u8, s32);
extern void DrawGlyph(struct Data_DrawGlyph_arg0 *, struct Data_DrawGlyph_arg1 *, s32, s32, s32, M2C_UNK *, u8 **, u8);
extern void target_0203c5c4_a2(struct Data_RenderTextInputCanvas_arg0 *, M2C_UNK *);
extern void SetSelectedEntrySprite(struct Data_SetSelectedEntrySprite_arg0 *, s32);
extern void RefreshTextEditorLines(struct Data_RefreshTextEditorLines_arg0 *);
extern void GetObjectKindLabelText(struct Data_GetObjectKindLabelText_arg0 *);
extern void DrawTextDefaultFont(struct Data_DrawTextDefaultFont_arg0 *, s32, s32, s32, s32);
extern void NNS_G2dCharCanvasInitForOBJ1D(struct Data_NNS_G2dCharCanvasInitForOBJ1D_arg0 *, s32, s32, s32, s32);
extern void NNSi_G2dTextCanvasDrawText(struct Data_NNSi_G2dTextCanvasDrawText_arg0 *, s32, s32, s32, s32, s8 *, s8, u8);
extern void MemCopy32(u32 *, s32, u32);


void RenderTextInputCanvas(struct Data_RenderTextInputCanvas_arg0 *arg0, int *arg1)
{
  int iVar1;
  struct Data_InitCanvasSurface_arg0 *arg0_00;
  uint uVar2;
  struct Data_IsBlankChar_arg1 *pDStack_28;
  for (uVar2 = 0; ((int) uVar2) < arg0->field_b4d8; uVar2 = uVar2 + 1)
  {
    arg0_00 = (struct Data_InitCanvasSurface_arg0 *) ((arg0->padding_11c + (uVar2 * 0x28)) + 0x1c);
    InitCanvasSurface(arg0_00, 2, 2);
    FillBufferRange((struct Data_FillBufferRange_arg0 *) arg0_00, 0);
    pDStack_28 = (struct Data_IsBlankChar_arg1 *) (arg0[1].padding_0 + (uVar2 * 3));
    iVar1 = IsBlankChar(arg0, pDStack_28);
    if (iVar1 == 0)
    {
      if (!(uVar2 == (arg0->field_b4d8 - 1U)))
      {
        arg0->field_b4dc = uVar2 + 1;
      }
      else
      {
        arg0->field_b4dc = uVar2;
      }
    }
    DrawGlyph((struct Data_DrawGlyph_arg0 *) arg0, (struct Data_DrawGlyph_arg1 *) ((arg0->padding_11c + (uVar2 * 0x170)) + 0x7754), 1, 0, (int) arg0_00, arg1, (uchar **) (&pDStack_28), '\x01');
  }

  SetSelectedEntrySprite((struct Data_SetSelectedEntrySprite_arg0 *) arg0, 1);
  return;
}



