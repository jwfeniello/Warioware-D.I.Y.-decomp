/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ValidateAndLoadTransferRecords ov005_021f01d0_usa_recovered_operand
#define ValidateRecordChecksum target_0202d95c_a2
#define IsValidArchiveHeader target_0202da58_a1
#define FindTransferRecordSlot target_02202ae0_a4
#define InitFourSlotsInvalid target_021efe84_a2
#define ProcessTransferStateTable target_021efea0_a2
#define GetTransferRecordDateAndApply target_02201554_a2
#define GetTransferRecordDateAndApplyAlt target_02201664_a2
#define GetTransferMessageBuffer target_02202524_a2
#define ForwardConnectionCommand target_02026894_a9
#define strcmp target_020ab570_a2
#define DaysBetweenTransferDates target_021de5a8_a2
#define IsTransferRecordSetEmpty target_021efa54_a0
#define HasTransferRecordName_021efb34 target_021efb34_a1
#define HasTransferRecordName_021efb78 target_021efb78_a1
#define HasMatchingTransferRecord target_021efbbc_a1
#define ProcessLastTransferEntry target_021efc68_a1
#define GetTransferEntryCappedCounter target_021f0774_a1
#define CanShowTransferEntry target_021f0880_a1
#define GetActiveTransferEntry target_021f0910_a0
#define MarkTransferPromptRequestAndCheckIdle target_021fc1d8_a1
#define TryOpenTransferPrompt target_022005a0_a4
#define DisableAllTransferSlots target_0220193c_a1
#define IsTransferWidgetInactive target_02202b90_a1
#define ExpandTextMarkers target_0200c084_a2
#define GetMessageString target_0200c3cc_a2
#define GetTransferContext_020263b8 target_020263b8_a0
#define GetTransferRecordInPair target_021ed528_a3
#define SelectTransferDialogSprites target_021fc8ec_a2
#define SetMessageArg target_0200c250_a3
#define GetCappedSceneCounter target_021f08d0_a1
#define CopyTilesWithDefault target_01ff87cc_a3
#define SetSpriteAnimationIndex target_0200aa2c_a2
#define SetControlVisibility target_0200ea20_a2
#define RestartControlAnimation target_0200f274_a2
#define Transfer_Call02022294 target_020266e4_a1
#define Transfer_Call02022360 target_020267d0_a1
#define ConfigurePromptActions_02038290 target_02038290_a16
#define ConfigurePromptWindow_020386ec target_020386ec_a4
#define MemFill32_0209561c target_0209561c_a3
#define MemClear target_020b68d0_a2
#define ParseTransferDate target_021de888_a4
#define ParseTransferRecordNumber target_021dea28_a1
#define FormatTransferNumber target_021debec_a6
#define UpdateTransferRecordValue target_021ef72c
#define LoadTransferScreenAssets target_021ef884_a3
#define ParseDateAndCheckTransferRecord target_021efae8_a2
#define ParseTransferDatesInRange target_021efc30_a2
#define GetTransferTimeRemaining target_021efc98_a5
#define ReadTransferDateField target_021efdc0_a5
#define ValidateTransferRecordBuffers target_021f007c_a5
#define DrawTransferRecordDates target_021f031c_a4
#define DrawTransferTimeRemaining target_021f0680_a2
#define UpdateTransferButton12Enabled target_021f1550_a2
#define ResetTransferRecordWidgetPair target_021f15b0_a1
#define SetTransferDialogTextForRecords target_021f15f4_a1
#define RefreshTransferRecordList target_021f43c0_a2
#define SetTransferBrowserControlsVisibility target_021f46a4_a1
#define ConfigureTransferSelectionBindings target_021f9d50_a15
#define ConfigureTransferSceneLayers target_021fa5b0_a2
#define ShowTransferModePanelLayout target_021fa784_a2
#define ShowTransferSelectionPreview target_021fae40_a4
#define SetTransferPanelCallback target_021fbcd8_a4
#define SetTransferPromptCallback target_021fc004_a4
#define StartAlternateTransferPromptAction target_021fc350_a3
#define SetTransferDialogText target_021fc71c_a3
#define ShowTransferMenuPrompt target_021fcb2c_a4
#define QueueTransferPromptCallbacks target_022007c8_a5
#define SetTransferSlotEnabled target_0220185c_a4
#define DrawSceneText_02201974 target_02201974_a6
#define RefreshTransferPanelEntrySprites target_02201b00_a4
#define SetTransferPromptEnabled target_02201bec_a3
#define SetTransferSelectionPreview target_02201e48_a4
#define SetTransferWidgetAnimations target_022025a8_a2
#define ConfigureTransferTransition target_0220276c_a5
#define StartTransferPromptAnimation target_02202800_a3
#define LoadTransferRecordData target_02202a90_a3
#define UpdateTransferNumberWidgets target_02202f1c_a2
#define ShowTransferModeIndicator target_0220356c_a3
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
struct Data_CopyTilesWithDefault_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u32 field_8;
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
struct Data_ExpandTextMarkers_arg0 {
    u32 field_0;
    u32 field_4;
};
struct Data_GetMessageString_result {
    u8 padding_0[1];
    s8 field_1;
    s8 field_2;
};
struct Data_SetControlVisibility_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_RestartControlAnimation_arg0 {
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
};
struct Data_GetTransferContext_020263b8_result_field0 {
    u8 field_0;
    u8 field_1;
    u8 field_2;
    u8 field_3;
    u8 padding_4[12];
    u32 field_10;
    u8 padding_14[4];
    s32 field_18;
    u32 field_1c;
    u8 padding_20[88];
    u32 field_78;
    u32 field_7c;
    u32 * field_80;
    u32 field_84;
    u32 field_88;
    u32 field_8c;
    u32 field_90;
    u32 field_94;
    u32 field_98;
    u32 field_9c;
    u32 field_a0;
    u8 field_a4;
    u8 padding_a5[3831];
    u32 field_f9c;
    u8 padding_fa0[12];
    u32 field_fac;
    u8 padding_fb0[8550];
    u8 field_3116;
    u8 padding_3117[52];
    u8 field_314b;
    u8 padding_314c[1];
    u8 field_314d;
    u8 padding_314e[2];
    u32 field_3150;
    u32 field_3154;
    u32 field_3158;
    u8 field_315c;
    u8 field_315d;
    u8 padding_315e[2];
    u32 field_3160;
    u32 field_3164;
    u32 field_3168;
    u8 field_316c;
    u8 padding_316d[3];
    u32 field_3170;
    u32 field_3174;
    u32 field_3178;
    u8 padding_317c[2];
    u8 field_317e;
    u8 padding_317f[1];
    u32 field_3180;
    u32 field_3184;
    u32 field_3188;
    u32 field_318c;
    u32 field_3190;
    u32 field_3194;
    u32 field_3198;
    u32 field_319c;
    u8 padding_31a0[4];
    u32 field_31a4;
    u8 field_31a8;
    u8 field_31a9;
    u8 field_31aa;
    u8 field_31ab;
    u8 field_31ac;
    u8 padding_31ad[3];
    u32 field_31b0;
    u32 field_31b4;
    u8 padding_31b8[4];
    u32 field_31bc;
    u32 field_31c0;
    u8 padding_31c4[8];
    u32 field_31cc;
    u32 * field_31d0;
    u32 field_31d4;
    u32 field_31d8;
    u8 padding_31dc[11];
    u8 field_31e7;
    u32 field_31e8;
    u8 padding_31ec[11];
    u8 field_31f7;
    u8 field_31f8;
};
struct Data_ForwardConnectionCommand_arg0_field0 {
    u8 padding_0[12672];
    u32 field_3180;
    u32 field_3184;
    u32 field_3188;
    u32 field_318c;
    u32 field_3190;
    u32 field_3194;
    u32 field_3198;
    u32 field_319c;
};
struct Data_ValidateRecordChecksum_arg0 {
    u16 field_0;
    u8 padding_2[14];
    u32 field_10;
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
struct Data_ConfigurePromptWindow_020386ec_arg0 {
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
struct Data_func_ov005_021fa5b0_arg0 {
    u8 padding_0[11340];
    u8 field_2c4c;
    u8 field_2c4d;
    u8 padding_2c4e[155846];
    u32 field_28d14;
    u8 padding_28d18[4];
    u32 field_28d1c;
};
struct Data_func_ov005_021fa784_arg0 {
    u8 padding_0[27936];
    u32 field_6d20;
    u32 field_6d24;
    u8 padding_6d28[72];
    u32 field_6d70;
    u32 field_6d74;
    u8 padding_6d78[128];
    u32 field_6df8;
    u32 field_6dfc;
    u8 padding_6e00[72];
    u32 field_6e48;
    u32 field_6e4c;
    u8 padding_6e50[138536];
    u32 field_28b78;
    u16 field_28b7c;
    u16 field_28b7e;
    u16 field_28b80;
    u16 field_28b82;
    u8 field_28b84;
    u8 padding_28b85[403];
    u32 field_28d18;
    u8 padding_28d1c[4];
    u32 field_28d20;
    u8 padding_28d24[40];
    u32 field_28d4c;
    u32 field_28d50;
};
struct Data_func_ov005_021fbcd8_arg0 {
    u8 padding_0[148];
    u32 field_94;
    u32 field_98;
    u8 padding_9c[9368];
    u32 field_2534;
    u8 padding_2538[4];
    u32 field_253c;
    s32 field_2540;
    u32 field_2544;
    s32 field_2548;
    u8 field_254c;
    u8 padding_254d[1];
    u8 field_254e;
    u8 field_254f;
    u8 padding_2550[12];
    u32 field_255c;
    u8 padding_2560[132];
    u32 field_25e4;
    u8 padding_25e8[4];
    u32 field_25ec;
    u8 padding_25f0[4];
    u8 field_25f4;
    u8 field_25f5;
    u8 field_25f6;
    u8 padding_25f7[529];
    u8 field_2808;
    u8 padding_2809[919];
    u32 field_2ba0;
    u8 padding_2ba4[12];
    u32 field_2bb0;
    u8 padding_2bb4[72];
    s16 field_2bfc;
    u8 padding_2bfe[446];
    u8 field_2dbc;
    u8 field_2dbd;
    u8 padding_2dbe[194];
    u32 field_2e80;
    u8 padding_2e84[12];
    u32 field_2e90;
    u8 padding_2e94[72];
    s16 field_2edc;
};
struct Data_func_ov005_02202800_arg0 {
    u8 padding_0[9804];
    u8 field_264c;
    u8 padding_264d[155999];
    u32 field_287ac;
    u8 padding_287b0[16];
    u8 field_287c0;
    u8 field_287c1;
    u8 padding_287c2[146];
    u32 field_28854;
    u32 field_28858;
    u8 padding_2885c[16];
    u32 field_2886c;
    u32 field_28870;
    u32 field_28874;
    u8 field_28878;
};
struct Data_func_ov005_021ef884_arg0 {
    u8 padding_0[9717];
    u8 field_25f5;
};
struct Data_func_ov005_021fc004_arg0 {
    u8 padding_0[148];
    u32 field_94;
    u32 field_98;
    u8 padding_9c[9394];
    u8 field_254e;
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
struct Data_func_ov005_021fcb2c_arg0 {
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
    u8 padding_199[164815];
    u8 field_28568;
    u8 field_28569;
    u8 padding_2856a[1986];
    u8 field_28d2c;
};
struct Data_func_ov005_021fcb2c_arg2 {
    u8 padding_0[20];
    u16 field_14;
    u16 field_16;
};
struct Data_func_ov005_02201974_arg0_field28c1c_field0 {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_func_ov005_02201974_arg0 {
    u8 padding_0[166940];
    struct Data_func_ov005_02201974_arg0_field28c1c_field0 ** field_28c1c;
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
struct Data_func_ov005_022025a8_arg0_field27fa4 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov005_022025a8_arg0_field28114 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov005_022025a8_arg0_field28284 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov005_022025a8_arg0_field283f4 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov005_022025a8_arg0 {
    u8 padding_0[163748];
    struct Data_func_ov005_022025a8_arg0_field27fa4 * field_27fa4;
    u8 padding_27fa8[12];
    u32 field_27fb4;
    u8 padding_27fb8[72];
    s16 field_28000;
    u8 padding_28002[274];
    struct Data_func_ov005_022025a8_arg0_field28114 * field_28114;
    u8 padding_28118[12];
    u32 field_28124;
    u8 padding_28128[72];
    s16 field_28170;
    u8 padding_28172[274];
    struct Data_func_ov005_022025a8_arg0_field28284 * field_28284;
    u8 padding_28288[12];
    u32 field_28294;
    u8 padding_28298[72];
    s16 field_282e0;
    u8 padding_282e2[274];
    struct Data_func_ov005_022025a8_arg0_field283f4 * field_283f4;
    u8 padding_283f8[12];
    u32 field_28404;
    u8 padding_28408[72];
    s16 field_28450;
};
struct Data_func_ov005_0220276c_arg0 {
    u8 padding_0[165804];
    u32 field_287ac;
    u8 padding_287b0[16];
    u8 field_287c0;
    u8 field_287c1;
    u8 padding_287c2[146];
    u32 field_28854;
    u32 field_28858;
    u8 padding_2885c[12];
    u32 field_28868;
    u32 field_2886c;
    u32 field_28870;
    u32 field_28874;
    u8 field_28878;
};
struct Data_func_ov005_02202a90_arg0 {
    u8 padding_0[237476];
    u32 field_39fa4;
};
struct Data_func_ov005_0220356c_arg0_field3688 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov005_0220356c_arg0 {
    u8 padding_0[12812];
    u8 field_320c;
    u8 field_320d;
    u8 padding_320e[10];
    u8 field_3218;
    u8 padding_3219[939];
    u8 field_35c4;
    u8 field_35c5;
    u8 padding_35c6[194];
    struct Data_func_ov005_0220356c_arg0_field3688 * field_3688;
    u8 padding_368c[12];
    u32 field_3698;
    u8 padding_369c[72];
    s16 field_36e4;
    u8 padding_36e6[152726];
    u16 field_28b7c;
    u8 padding_28b7e[4];
    u16 field_28b82;
    u8 field_28b84;
    u8 padding_28b85[403];
    u32 field_28d18;
    u8 padding_28d1c[4];
    u32 field_28d20;
    u8 padding_28d24[40];
    u32 field_28d4c;
    u32 field_28d50;
};
struct Data_func_ov005_021fc8ec_result {
    u8 padding_0[20];
    u16 field_14;
    u16 field_16;
};
struct Data_func_ov005_021fae40_arg0 {
    u8 padding_0[9556];
    u32 field_2554;
    u8 padding_2558[164];
    u32 field_25fc;
    u32 field_2600;
    u32 field_2604;
    u32 field_2608;
    u32 field_260c;
    u32 field_2610;
    u32 field_2614;
    u32 field_2618;
    u8 field_261c;
    u8 field_261d;
    u8 field_261e;
    u8 field_261f;
    u8 field_2620;
    u8 padding_2621[43];
    u8 field_264c;
    u8 padding_264d[431];
    u8 field_27fc;
    u8 field_27fd;
    u8 padding_27fe[1826];
    u16 field_2f20;
    u16 field_2f22;
    u8 padding_2f24[8];
    u8 field_2f2c;
    u8 field_2f2d;
    u8 padding_2f2e[178];
    s32 field_2fe0;
    s32 field_2fe4;
    u16 field_2fe8;
    u8 padding_2fea[1];
    u8 field_2feb;
    u8 padding_2fec[4];
    u32 field_2ff0;
    u8 padding_2ff4[12];
    u32 field_3000;
    u8 padding_3004[72];
    s16 field_304c;
    u8 padding_304e[66];
    u16 field_3090;
    u8 padding_3092[10];
    u8 field_309c;
    u8 field_309d;
    u8 padding_309e[194];
    u32 field_3160;
    u8 padding_3164[12];
    u32 field_3170;
    u8 padding_3174[72];
    s16 field_31bc;
    u8 padding_31be[129598];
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
    u8 padding_22c98[504];
    u32 field_22e90;
    u32 field_22e94;
    u8 padding_22e98[22084];
    u32 field_284dc;
    u32 field_284e0;
    u8 padding_284e4[712];
    u32 field_287ac;
    u8 padding_287b0[16];
    u8 field_287c0;
    u8 padding_287c1[147];
    u32 field_28854;
    u32 field_28858;
    u8 padding_2885c[12];
    u32 field_28868;
    u32 field_2886c;
    u32 field_28870;
    u32 field_28874;
    u8 field_28878;
    u8 padding_28879[1179];
    u32 field_28d14;
    u8 padding_28d18[4];
    u32 field_28d1c;
    u8 padding_28d20[240];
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
struct Data_func_ov005_02202b90_arg0 {
    u8 padding_0[504];
    u32 field_1f8;
    u32 field_1fc;
};
struct Data_func_ov005_021f9d50_arg0 {
    u8 padding_0[9551];
    u8 field_254f;
    u8 padding_2550[1];
    u8 field_2551;
    u8 padding_2552[2];
    u32 field_2554;
    u8 padding_2558[8];
    u32 field_2560;
    u32 field_2564;
    u32 field_2568;
    u32 field_256c;
    u32 field_2570;
    u32 field_2574;
    u32 field_2578;
    u32 field_257c;
    u32 field_2580;
    u32 field_2584;
    u8 padding_2588[35];
    u8 field_25ab;
    u8 field_25ac;
    u8 padding_25ad[27];
    u32 field_25c8;
    u32 field_25cc;
    u8 padding_25d0[14];
    u8 field_25de;
    u8 padding_25df[5];
    u32 field_25e4;
    u8 padding_25e8[4];
    u32 field_25ec;
    u8 padding_25f0[5];
    u8 field_25f5;
    u8 field_25f6;
    u8 padding_25f7[529];
    u8 field_2808;
    u8 padding_2809[1091];
    u8 field_2c4c;
    u8 field_2c4d;
    u8 padding_2c4e[6902];
    u8 field_4744;
    u8 field_4745;
    u8 padding_4746[366];
    u8 field_48b4;
    u8 field_48b5;
    u8 padding_48b6[9046];
    u8 field_6c0c;
    u8 field_6c0d;
    u8 padding_6c0e[39046];
    u8 field_10494;
    u8 padding_10495[36223];
    u8 field_19214;
    u8 field_19215;
    u8 padding_19216[182];
    u32 field_192cc;
    u32 field_192d0;
    u16 field_192d4;
    u8 padding_192d6[2];
    u32 field_192d8;
    u8 padding_192dc[33884];
    u8 field_21738;
    u8 padding_21739[1011];
    u32 field_21b2c;
    u32 field_21b30;
    u8 padding_21b34[3080];
    u16 field_2273c;
    u16 field_2273e;
    u8 padding_22740[8];
    u8 field_22748;
    u8 field_22749;
    u8 padding_2274a[10];
    u8 field_22754;
    u8 padding_22755[135];
    u32 field_227dc;
    u32 field_227e0;
    u8 padding_227e4[916];
    u32 field_22b78;
    u32 field_22b7c;
    u32 field_22b80;
    s32 field_22b84;
    u8 padding_22b88[4];
    u32 field_22b8c;
    u16 field_22b90;
    u8 field_22b92;
    u8 field_22b93;
    u8 field_22b94;
    u8 field_22b95;
    u8 padding_22b96[2];
    u32 field_22b98;
    u8 padding_22b9c[24];
    u32 field_22bb4;
    u32 field_22bb8;
    u8 padding_22bbc[8];
    u32 field_22bc4;
    u32 field_22bc8;
    u32 field_22bcc;
    u32 field_22bd0;
    u32 field_22bd4;
    u8 padding_22bd8[36];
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
    u8 padding_22c98[268];
    u32 field_22da4;
    u8 padding_22da8[84];
    u32 field_22dfc;
    u32 field_22e00;
    u8 padding_22e04[4];
    u32 field_22e08;
    u32 field_22e0c;
    u8 padding_22e10[128];
    u32 field_22e90;
    u32 field_22e94;
    u8 padding_22e98[22992];
    u32 field_28868;
    u8 padding_2886c[792];
    u8 field_28b84;
    u8 padding_28b85[399];
    u32 field_28d14;
    u32 field_28d18;
    u32 field_28d1c;
    u32 field_28d20;
    u8 padding_28d24[236];
    u8 field_28e10;
    u8 field_28e11;
    u8 field_28e12;
    u8 padding_28e13[13];
    u32 field_28e20;
    u8 padding_28e24[8];
    u32 field_28e2c;
    u8 padding_28e30[12];
    u32 field_28e3c;
    u8 padding_28e40[69988];
    u32 field_39fa4;
    u16 * field_39fa8;
};
struct Data_func_ov005_021fc350_arg0 {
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
struct Data_func_ov005_022007c8_arg0 {
    u8 padding_0[148];
    u32 field_94;
    u32 field_98;
    u8 padding_9c[9368];
    u32 field_2534;
    u8 padding_2538[22];
    u8 field_254e;
    u8 padding_254f[253];
    u8 field_264c;
};
struct Data_func_ov005_022005a0_arg0 {
    u8 padding_0[148];
    u32 field_94;
    u32 field_98;
    u8 padding_9c[348];
    u32 field_1f8;
    u32 field_1fc;
    u8 padding_200[9038];
    u8 field_254e;
    u8 padding_254f[157565];
    u32 field_28ccc;
};
struct Data_func_ov005_021ed528_result {
    u8 field_0;
    u8 padding_1[3];
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
    u32 field_14;
    u32 field_18;
};
struct Data_func_ov005_021eec90_arg0 {
    u8 padding_0[148];
    u32 field_94;
    u32 field_98;
    u8 padding_9c[9394];
    u8 field_254e;
    u8 padding_254f[253];
    u8 field_264c;
};
struct Data_func_ov005_021eed24_arg0_field2438 {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_func_ov005_021eed24_arg0 {
    u8 padding_0[9272];
    struct Data_func_ov005_021eed24_arg0_field2438 * field_2438;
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
    u8 padding_24b5[156];
    u8 field_2551;
    u8 padding_2552[2];
    u32 field_2554;
    u8 padding_2558[8];
    u32 field_2560;
    u32 field_2564;
    u32 field_2568;
    u32 field_256c;
    u32 field_2570;
    u32 field_2574;
    u32 field_2578;
    u32 field_257c;
    u32 field_2580;
    u32 field_2584;
    u8 padding_2588[35];
    u8 field_25ab;
    u8 field_25ac;
    u8 padding_25ad[27];
    u32 field_25c8;
    u32 field_25cc;
    u8 padding_25d0[14];
    u8 field_25de;
    u8 padding_25df[5];
    u32 field_25e4;
    u8 padding_25e8[4];
    u32 field_25ec;
    u8 padding_25f0[5];
    u8 field_25f5;
    u8 field_25f6;
    u8 padding_25f7[529];
    u8 field_2808;
    u8 padding_2809[17411];
    u8 field_6c0c;
    u8 field_6c0d;
    u8 padding_6c0e[39046];
    u8 field_10494;
    u8 padding_10495[36223];
    u8 field_19214;
    u8 field_19215;
    u8 padding_19216[39266];
    u32 field_22b78;
    u8 padding_22b7c[8];
    s32 field_22b84;
    u8 padding_22b88[10];
    u8 field_22b92;
    u8 field_22b93;
    u8 padding_22b94[1];
    u8 field_22b95;
    u8 padding_22b96[2];
    u32 field_22b98;
    u8 padding_22b9c[24];
    u32 field_22bb4;
    u32 field_22bb8;
    u8 padding_22bbc[8];
    u32 field_22bc4;
    u32 field_22bc8;
    u32 field_22bcc;
    u32 field_22bd0;
    u8 padding_22bd4[700];
    u32 field_22e90;
    u32 field_22e94;
    u8 padding_22e98[24188];
    u32 field_28d14;
    u8 padding_28d18[4];
    u32 field_28d1c;
    u8 padding_28d20[236];
    u32 field_28e0c;
    u8 padding_28e10[1];
    u8 field_28e11;
    u8 padding_28e12[26];
    u32 field_28e2c;
    u8 padding_28e30[12];
    u32 field_28e3c;
    u8 padding_28e40[69988];
    u32 field_39fa4;
    u32 field_39fa8;
};
struct Data_func_ov005_021eee5c_arg0 {
    u8 padding_0[310];
    u16 field_136;
    u8 padding_138[4];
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
    u8 padding_855[7391];
    u32 field_2534;
    u8 padding_2538[148];
    u32 field_25cc;
    u8 padding_25d0[155544];
    u8 field_28568;
    u8 field_28569;
    u8 padding_2856a[186];
    u16 field_28624;
    u16 field_28626;
    u8 padding_28628[1696];
    u32 field_28cc8;
    u32 field_28ccc;
    u8 padding_28cd0[92];
    u8 field_28d2c;
};
struct Data_func_ov005_02202ae0_arg0 {
    u8 padding_0[237476];
    u32 field_39fa4;
};
struct Data_func_ov005_02202ae0_arg2 {
    u8 padding_0[24];
    u32 field_18;
    u8 padding_1c[137];
    u8 field_a5;
    u8 padding_a6[46];
    u32 field_d4;
    u8 padding_d8[8];
    u16 field_e0;
    u8 padding_e2[2];
    u32 field_e4;
};
struct Data_func_ov005_02202f1c_arg0 {
    u8 padding_0[14132];
    u8 field_3734;
    u8 field_3735;
    u8 padding_3736[2];
    s32 field_3738;
    u8 padding_373c[4];
    u8 field_3740;
    u8 padding_3741[23];
    void * field_3758;
    u32 field_375c;
    u8 padding_3760[12];
    u32 field_376c;
    u8 padding_3770[80];
    u32 field_37c0;
    u32 field_37c4;
    u32 field_37c8;
    u32 field_37cc;
    u8 padding_37d0[60];
    u8 field_380c;
    u8 field_380d;
    u8 padding_380e[366];
    u8 field_397c;
    u8 field_397d;
    u8 padding_397e[152770];
    u8 field_28e40;
    u8 field_28e41;
    u8 field_28e42;
    u8 padding_28e43[1];
    s32 field_28e44;
};
struct Data_func_ov005_021eef98_arg0 {
    u8 padding_0[148];
    u32 field_94;
    u32 field_98;
    u8 padding_9c[154];
    u16 field_136;
    u8 padding_138[4];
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
    u8 padding_200[9012];
    u32 field_2534;
    u8 padding_2538[22];
    u8 field_254e;
    u8 padding_254f[5];
    u32 field_2554;
    u8 padding_2558[48];
    u32 field_2588;
    u32 field_258c;
    u8 padding_2590[108];
    u32 field_25fc;
    u32 field_2600;
    u32 field_2604;
    u32 field_2608;
    u32 field_260c;
    u32 field_2610;
    u32 field_2614;
    u32 field_2618;
    u8 field_261c;
    u8 field_261d;
    u8 field_261e;
    u8 field_261f;
    u8 field_2620;
    u8 padding_2621[2303];
    u16 field_2f20;
    u16 field_2f22;
    u8 padding_2f24[188];
    u32 field_2fe0;
    u32 field_2fe4;
    u8 padding_2fe8[3];
    u8 field_2feb;
    u8 padding_2fec[164];
    u16 field_3090;
    u8 padding_3092[130558];
    u32 field_22e90;
    u32 field_22e94;
    u8 padding_22e98[22084];
    u32 field_284dc;
    u32 field_284e0;
    u8 padding_284e4[132];
    u8 field_28568;
    u8 field_28569;
    u8 padding_2856a[746];
    u32 field_28854;
    u32 field_28858;
    u8 padding_2885c[12];
    u32 field_28868;
    u8 padding_2886c[1216];
    u8 field_28d2c;
    u8 padding_28d2d[228];
    u8 field_28e11;
    u8 padding_28e12[26];
    u32 field_28e2c;
    u8 padding_28e30[12];
    u32 field_28e3c;
};
struct Data_func_ov005_021ef388_arg0 {
    u8 padding_0[9608];
    u32 field_2588;
    u32 field_258c;
};
struct Data_func_ov005_021ef77c_arg0_field2438 {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_func_ov005_021ef77c_arg0 {
    u8 padding_0[9272];
    struct Data_func_ov005_021ef77c_arg0_field2438 * field_2438;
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
    u8 padding_24b5[156];
    u8 field_2551;
    u8 padding_2552[2];
    u32 field_2554;
    u8 padding_2558[8];
    u32 field_2560;
    u32 field_2564;
    u32 field_2568;
    u32 field_256c;
    u32 field_2570;
    u32 field_2574;
    u32 field_2578;
    u32 field_257c;
    u32 field_2580;
    u32 field_2584;
    u8 padding_2588[35];
    u8 field_25ab;
    u8 field_25ac;
    u8 padding_25ad[27];
    u32 field_25c8;
    u32 field_25cc;
    u8 padding_25d0[14];
    u8 field_25de;
    u8 padding_25df[5];
    u32 field_25e4;
    u8 padding_25e8[4];
    u32 field_25ec;
    u8 padding_25f0[5];
    u8 field_25f5;
    u8 field_25f6;
    u8 padding_25f7[529];
    u8 field_2808;
    u8 padding_2809[17411];
    u8 field_6c0c;
    u8 field_6c0d;
    u8 padding_6c0e[39046];
    u8 field_10494;
    u8 padding_10495[36223];
    u8 field_19214;
    u8 field_19215;
    u8 padding_19216[39266];
    u32 field_22b78;
    u8 padding_22b7c[8];
    s32 field_22b84;
    u8 padding_22b88[10];
    u8 field_22b92;
    u8 field_22b93;
    u8 padding_22b94[1];
    u8 field_22b95;
    u8 padding_22b96[2];
    u32 field_22b98;
    u8 padding_22b9c[24];
    u32 field_22bb4;
    u32 field_22bb8;
    u8 padding_22bbc[8];
    u32 field_22bc4;
    u32 field_22bc8;
    u32 field_22bcc;
    u32 field_22bd0;
    u8 padding_22bd4[700];
    u32 field_22e90;
    u32 field_22e94;
    u8 padding_22e98[24188];
    u32 field_28d14;
    u8 padding_28d18[4];
    u32 field_28d1c;
    u8 padding_28d20[236];
    u32 field_28e0c;
    u8 padding_28e10[1];
    u8 field_28e11;
    u8 padding_28e12[26];
    u32 field_28e2c;
    u8 padding_28e30[12];
    u32 field_28e3c;
    u8 padding_28e40[69988];
    u32 field_39fa4;
    u32 field_39fa8;
};
struct Data_func_ov005_021ef9ec_arg0 {
    u8 padding_0[9524];
    u32 field_2534;
    u8 padding_2538[4];
    u32 field_253c;
    s32 field_2540;
    u32 field_2544;
    s32 field_2548;
    u8 field_254c;
    u8 padding_254d[2];
    u8 field_254f;
    u8 padding_2550[12];
    u32 field_255c;
    u8 padding_2560[149];
    u8 field_25f5;
    u8 padding_25f6[86];
    u8 field_264c;
    u8 padding_264d[4327];
    u8 field_3734;
    u8 field_3735;
    u8 padding_3736[2];
    s32 field_3738;
    u8 padding_373c[4];
    u8 field_3740;
    u8 padding_3741[23];
    void * field_3758;
    u32 field_375c;
    u8 padding_3760[12];
    u32 field_376c;
    u8 padding_3770[80];
    u32 field_37c0;
    u32 field_37c4;
    u32 field_37c8;
    u32 field_37cc;
    u8 padding_37d0[60];
    u8 field_380c;
    u8 field_380d;
    u8 padding_380e[366];
    u8 field_397c;
    u8 field_397d;
    u8 padding_397e[57750];
    u8 field_11b14;
    u8 field_11b15;
    u8 padding_11b16[9046];
    u8 field_13e6c;
    u8 field_13e6d;
    u8 padding_13e6e[1686];
    u8 field_14504;
    u8 field_14505;
    u8 padding_14506[12238];
    u8 field_174d4;
    u8 field_174d5;
    u8 padding_174d6[3158];
    u8 field_1812c;
    u8 field_1812d;
    u8 padding_1812e[366];
    u8 field_1829c;
    u8 field_1829d;
    u8 padding_1829e[66830];
    u32 field_287ac;
    u8 padding_287b0[164];
    u32 field_28854;
    u32 field_28858;
    u8 padding_2885c[16];
    u32 field_2886c;
    u32 field_28870;
    u32 field_28874;
    u8 field_28878;
    u8 padding_28879[1479];
    u8 field_28e40;
    u8 field_28e41;
    u8 field_28e42;
    u8 padding_28e43[1];
    s32 field_28e44;
};
struct Data_func_ov005_021efea0_arg0 {
    u8 padding_0[9512];
    void * field_2528;
    u32 field_252c;
};
struct Data_func_ov005_021effe0_arg0 {
    u8 padding_0[9553];
    u8 field_2551;
    u8 padding_2552[2];
    u32 field_2554;
    u8 padding_2558[4];
    u32 field_255c;
    u8 padding_2560[75];
    u8 field_25ab;
    u8 padding_25ac[32];
    u32 field_25cc;
    u8 padding_25d0[12];
    u8 field_25dc;
    u8 padding_25dd[27];
    u32 field_25f8;
    u8 padding_25fc[4408];
    u8 field_3734;
    u8 padding_3735[3];
    s32 field_3738;
    u8 padding_373c[4];
    u8 field_3740;
    u8 padding_3741[43];
    u32 field_376c;
    u8 padding_3770[80];
    u32 field_37c0;
    u32 field_37c4;
    u32 field_37c8;
    u32 field_37cc;
    u8 padding_37d0[128704];
    u32 field_22e90;
    u32 field_22e94;
    u8 padding_22e98[22992];
    u32 field_28868;
    u8 padding_2886c[1444];
    u8 field_28e10;
    u8 field_28e11;
    u8 field_28e12;
    u8 padding_28e13[1];
    u32 field_28e14;
    u32 field_28e18;
    u32 field_28e1c;
    u32 field_28e20;
    u32 field_28e24;
    u32 field_28e28;
    u32 field_28e2c;
    u8 padding_28e30[12];
    u32 field_28e3c;
    u8 field_28e40;
    u8 field_28e41;
    u8 field_28e42;
    u8 padding_28e43[1];
    s32 field_28e44;
    u8 padding_28e48[69980];
    u32 field_39fa4;
};
struct Data_func_ov005_021f007c_arg0 {
    u8 padding_0[237476];
    u32 field_39fa4;
};
struct Data_func_ov005_021f00d8_arg0 {
    u8 padding_0[237476];
    u32 field_39fa4;
};
struct Data_func_ov005_021f01d0_arg0 {
    u8 padding_0[9512];
    void * field_2528;
    u32 field_252c;
    u8 padding_2530[227956];
    u32 field_39fa4;
};
struct Data_func_ov005_021f031c_arg0_field28c14 {
    u8 padding_0[4];
    u32 field_4;
    u32 field_8;
};
struct Data_func_ov005_021f031c_arg0_field28c18 {
    u8 padding_0[20];
    u32 * field_14;
};
struct Data_func_ov005_021f031c_arg0_field28c1c_field0 {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_func_ov005_021f031c_arg0_field28c1c {
    struct Data_func_ov005_021f031c_arg0_field28c1c_field0 * field_0;
    u32 field_4;
};
struct Data_func_ov005_021f031c_arg0 {
    u8 padding_0[166876];
    u32 field_28bdc;
    u32 field_28be0;
    u8 padding_28be4[48];
    struct Data_func_ov005_021f031c_arg0_field28c14 * field_28c14;
    struct Data_func_ov005_021f031c_arg0_field28c18 * field_28c18;
    struct Data_func_ov005_021f031c_arg0_field28c1c * field_28c1c;
    u32 field_28c20;
};
struct Data_func_ov005_021f0680_arg0_field28c14 {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_func_ov005_021f0680_arg0_field28c1c_field0 {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_func_ov005_021f0680_arg0 {
    u8 padding_0[166876];
    u32 field_28bdc;
    u32 field_28be0;
    u8 padding_28be4[48];
    struct Data_func_ov005_021f0680_arg0_field28c14 * field_28c14;
    u8 padding_28c18[4];
    struct Data_func_ov005_021f0680_arg0_field28c1c_field0 ** field_28c1c;
};
struct Data_func_ov005_021f43c0_arg0 {
    u8 padding_0[9551];
    u8 field_254f;
    u8 padding_2550[1];
    u8 field_2551;
    u8 padding_2552[2];
    u32 field_2554;
    u8 padding_2558[4];
    u32 field_255c;
    u8 padding_2560[75];
    u8 field_25ab;
    u8 padding_25ac[32];
    u32 field_25cc;
    u8 padding_25d0[40];
    u32 field_25f8;
    u8 padding_25fc[4408];
    u8 field_3734;
    u8 field_3735;
    u8 padding_3736[2];
    s32 field_3738;
    u8 padding_373c[4];
    u8 field_3740;
    u8 padding_3741[23];
    void * field_3758;
    u32 field_375c;
    u8 padding_3760[12];
    u32 field_376c;
    u8 padding_3770[80];
    u32 field_37c0;
    u32 field_37c4;
    u32 field_37c8;
    u32 field_37cc;
    u8 padding_37d0[60];
    u8 field_380c;
    u8 field_380d;
    u8 padding_380e[366];
    u8 field_397c;
    u8 field_397d;
    u8 padding_397e[127614];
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
    u8 padding_22c98[268];
    u32 field_22da4;
    u8 padding_22da8[84];
    u32 field_22dfc;
    u32 field_22e00;
    u8 padding_22e04[4];
    u32 field_22e08;
    u32 field_22e0c;
    u8 padding_22e10[128];
    u32 field_22e90;
    u32 field_22e94;
    u8 padding_22e98[22992];
    u32 field_28868;
    u8 padding_2886c[1444];
    u8 field_28e10;
    u8 field_28e11;
    u8 field_28e12;
    u8 padding_28e13[1];
    u32 field_28e14;
    u32 field_28e18;
    u32 field_28e1c;
    u32 field_28e20;
    u32 field_28e24;
    u32 field_28e28;
    u32 field_28e2c;
    u8 padding_28e30[12];
    u32 field_28e3c;
    u8 field_28e40;
    u8 field_28e41;
    u8 field_28e42;
    u8 padding_28e43[1];
    s32 field_28e44;
    u8 padding_28e48[69980];
    u32 field_39fa4;
};
struct Data_func_ov005_021f46a4_arg0 {
    u8 padding_0[72468];
    u8 field_11b14;
    u8 field_11b15;
    u8 padding_11b16[9046];
    u8 field_13e6c;
    u8 field_13e6d;
    u8 padding_13e6e[1686];
    u8 field_14504;
    u8 field_14505;
    u8 padding_14506[12238];
    u8 field_174d4;
    u8 field_174d5;
    u8 padding_174d6[3158];
    u8 field_1812c;
    u8 field_1812d;
    u8 padding_1812e[366];
    u8 field_1829c;
    u8 field_1829d;
};
struct Data_func_ov005_021f0da8_arg0_field181f0 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov005_021f0da8_arg0_field28c14 {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_func_ov005_021f0da8_arg0_field28c1c_field0 {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_func_ov005_021f0da8_arg0 {
    u8 padding_0[148];
    u32 field_94;
    u32 field_98;
    u8 padding_9c[9394];
    u8 field_254e;
    u8 field_254f;
    u8 padding_2550[12];
    u32 field_255c;
    u8 padding_2560[144];
    u32 field_25f0;
    u8 padding_25f4[1];
    u8 field_25f5;
    u8 field_25f6;
    u8 padding_25f7[529];
    u8 field_2808;
    u8 padding_2809[1091];
    u8 field_2c4c;
    u8 field_2c4d;
    u8 padding_2c4e[16318];
    u8 field_6c0c;
    u8 field_6c0d;
    u8 padding_6c0e[214];
    u8 field_6ce4;
    u8 field_6ce5;
    u8 padding_6ce6[214];
    u8 field_6dbc;
    u8 field_6dbd;
    u8 padding_6dbe[44374];
    u8 field_11b14;
    u8 field_11b15;
    u8 padding_11b16[214];
    u8 field_11bec;
    u8 field_11bed;
    u8 padding_11bee[366];
    u8 field_11d5c;
    u8 field_11d5d;
    u8 padding_11d5e[8462];
    u8 field_13e6c;
    u8 field_13e6d;
    u8 padding_13e6e[1686];
    u8 field_14504;
    u8 field_14505;
    u8 padding_14506[12238];
    u8 field_174d4;
    u8 field_174d5;
    u8 padding_174d6[3158];
    u8 field_1812c;
    u8 field_1812d;
    u8 padding_1812e[194];
    struct Data_func_ov005_021f0da8_arg0_field181f0 * field_181f0;
    u8 padding_181f4[12];
    u32 field_18200;
    u8 padding_18204[72];
    s16 field_1824c;
    u8 padding_1824e[78];
    u8 field_1829c;
    u8 field_1829d;
    u8 padding_1829e[64774];
    u32 field_27fa4;
    u8 padding_27fa8[12];
    u32 field_27fb4;
    u8 padding_27fb8[72];
    s16 field_28000;
    u8 padding_28002[274];
    u32 field_28114;
    u8 padding_28118[12];
    u32 field_28124;
    u8 padding_28128[72];
    s16 field_28170;
    u8 padding_28172[274];
    u32 field_28284;
    u8 padding_28288[12];
    u32 field_28294;
    u8 padding_28298[72];
    s16 field_282e0;
    u8 padding_282e2[274];
    u32 field_283f4;
    u8 padding_283f8[12];
    u32 field_28404;
    u8 padding_28408[72];
    s16 field_28450;
    u8 padding_28452[1834];
    u16 field_28b7c;
    u8 padding_28b7e[4];
    u16 field_28b82;
    u8 field_28b84;
    u8 padding_28b85[87];
    u32 field_28bdc;
    u32 field_28be0;
    u8 padding_28be4[48];
    struct Data_func_ov005_021f0da8_arg0_field28c14 * field_28c14;
    u8 padding_28c18[4];
    struct Data_func_ov005_021f0da8_arg0_field28c1c_field0 ** field_28c1c;
    u8 padding_28c20[168];
    u32 field_28cc8;
    u32 field_28ccc;
    u8 padding_28cd0[68];
    u32 field_28d14;
    u32 field_28d18;
    u32 field_28d1c;
    u32 field_28d20;
    u8 padding_28d24[40];
    u32 field_28d4c;
    u32 field_28d50;
    u8 padding_28d54[120];
    u32 field_28dcc;
    u32 field_28dd0;
    u8 padding_28dd4[16];
    u32 field_28de4;
    u32 field_28de8;
    u8 padding_28dec[32];
    u32 field_28e0c;
    u8 padding_28e10[70036];
    u32 field_39fa4;
};
struct Data_func_ov005_021f1370_arg0 {
    u8 padding_0[504];
    u32 field_1f8;
    u32 field_1fc;
    u8 padding_200[9028];
    u32 field_2544;
    u8 padding_2548[5];
    u8 field_254d;
};
struct Data_func_ov005_021f13e4_arg0 {
    u8 padding_0[148];
    u32 field_94;
    u32 field_98;
    u8 padding_9c[9368];
    u32 field_2534;
    u8 padding_2538[22];
    u8 field_254e;
    u8 padding_254f[253];
    u8 field_264c;
};
struct Data_func_ov005_021f1550_arg0 {
    u8 padding_0[9712];
    u32 field_25f0;
};
struct Data_func_ov005_021f15b0_arg0 {
    u8 padding_0[9551];
    u8 field_254f;
    u8 padding_2550[156272];
    u8 field_287c0;
    u8 padding_287c1[171];
    u32 field_2886c;
};
struct Data_func_ov005_021f15f4_arg0_field2438 {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_func_ov005_021f15f4_arg0 {
    u8 padding_0[9272];
    struct Data_func_ov005_021f15f4_arg0_field2438 * field_2438;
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
    u8 padding_24b5[315];
    u32 field_25f0;
    u8 padding_25f4[157720];
    u32 field_28e0c;
};
struct Data_func_ov005_021f1684_arg0 {
    u8 padding_0[9524];
    u32 field_2534;
    u8 padding_2538[4];
    u32 field_253c;
    s32 field_2540;
    u32 field_2544;
    s32 field_2548;
    u8 field_254c;
    u8 padding_254d[2];
    u8 field_254f;
    u8 padding_2550[12];
    u32 field_255c;
    u8 padding_2560[144];
    u32 field_25f0;
    u8 padding_25f4[88];
    u8 field_264c;
    u8 padding_264d[155999];
    u32 field_287ac;
    u8 padding_287b0[164];
    u32 field_28854;
    u32 field_28858;
    u8 padding_2885c[16];
    u32 field_2886c;
    u32 field_28870;
    u32 field_28874;
    u8 field_28878;
};
struct Data_func_ov005_021f1718_arg0 {
    u8 padding_0[148];
    u32 field_94;
    u32 field_98;
    u8 padding_9c[9394];
    u8 field_254e;
    u8 padding_254f[253];
    u8 field_264c;
};
struct Data_func_ov005_021f17ec_arg0_field2438 {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_func_ov005_021f17ec_arg0_field181f0 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov005_021f17ec_arg0_field28c14 {
    u8 padding_0[4];
    u32 field_4;
    u32 field_8;
};
struct Data_func_ov005_021f17ec_arg0_field28c1c_field0 {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_func_ov005_021f17ec_arg0_field28c1c {
    struct Data_func_ov005_021f17ec_arg0_field28c1c_field0 * field_0;
    u32 field_4;
};
struct Data_func_ov005_021f17ec_arg0 {
    u8 padding_0[148];
    u32 field_94;
    u32 field_98;
    u8 padding_9c[9116];
    struct Data_func_ov005_021f17ec_arg0_field2438 * field_2438;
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
    u8 padding_24b5[153];
    u8 field_254e;
    u8 padding_254f[5];
    u32 field_2554;
    u8 padding_2558[158];
    u8 field_25f6;
    u8 padding_25f7[529];
    u8 field_2808;
    u8 padding_2809[1091];
    u8 field_2c4c;
    u8 field_2c4d;
    u8 padding_2c4e[61126];
    u8 field_11b14;
    u8 field_11b15;
    u8 padding_11b16[9046];
    u8 field_13e6c;
    u8 field_13e6d;
    u8 padding_13e6e[1686];
    u8 field_14504;
    u8 field_14505;
    u8 padding_14506[12238];
    u8 field_174d4;
    u8 field_174d5;
    u8 padding_174d6[3158];
    u8 field_1812c;
    u8 field_1812d;
    u8 padding_1812e[194];
    struct Data_func_ov005_021f17ec_arg0_field181f0 * field_181f0;
    u8 padding_181f4[12];
    u32 field_18200;
    u8 padding_18204[72];
    s16 field_1824c;
    u8 padding_1824e[78];
    u8 field_1829c;
    u8 field_1829d;
    u8 padding_1829e[43358];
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
    u8 padding_22c98[504];
    u32 field_22e90;
    u32 field_22e94;
    u8 padding_22e98[23780];
    u16 field_28b7c;
    u8 padding_28b7e[4];
    u16 field_28b82;
    u8 field_28b84;
    u8 padding_28b85[91];
    u32 field_28be0;
    u8 padding_28be4[48];
    struct Data_func_ov005_021f17ec_arg0_field28c14 * field_28c14;
    u32 field_28c18;
    struct Data_func_ov005_021f17ec_arg0_field28c1c * field_28c1c;
    u32 field_28c20;
    u8 padding_28c24[240];
    u32 field_28d14;
    u32 field_28d18;
    u32 field_28d1c;
    u32 field_28d20;
    u8 padding_28d24[40];
    u32 field_28d4c;
    u32 field_28d50;
    u8 padding_28d54[120];
    u32 field_28dcc;
    u32 field_28dd0;
    u8 padding_28dd4[24];
    u32 field_28dec;
    u32 field_28df0;
    u8 padding_28df4[24];
    u32 field_28e0c;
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
struct Data_func_ov005_021f19d4_arg0_field28c14 {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_func_ov005_021f19d4_arg0 {
    u8 padding_0[504];
    u32 field_1f8;
    u32 field_1fc;
    u8 padding_200[9028];
    u32 field_2544;
    u8 padding_2548[5];
    u8 field_254d;
    u8 padding_254e[157330];
    u32 field_28be0;
    u8 padding_28be4[48];
    struct Data_func_ov005_021f19d4_arg0_field28c14 * field_28c14;
    u8 padding_28c18[4];
    u32 field_28c1c;
};
struct Data_func_ov005_021f1d2c_arg0 {
    u8 padding_0[148];
    u32 field_94;
    u32 field_98;
    u8 padding_9c[9394];
    u8 field_254e;
    u8 padding_254f[145];
    s32 field_25e0;
    u8 padding_25e4[104];
    u8 field_264c;
    u8 padding_264d[39];
    u32 field_2674;
    u8 padding_2678[12];
    u32 field_2684;
    u8 padding_2688[88];
    u32 field_26e0;
    u32 field_26e4;
    u8 padding_26e8[2852];
    u8 field_320c;
    u8 field_320d;
    u8 padding_320e[10];
    u8 field_3218;
    u8 padding_3219[939];
    u8 field_35c4;
    u8 field_35c5;
    u8 padding_35c6[194];
    u32 field_3688;
    u8 padding_368c[12];
    u32 field_3698;
    u8 padding_369c[72];
    s16 field_36e4;
    u8 padding_36e6[151750];
    u32 field_287ac;
    u8 padding_287b0[164];
    u32 field_28854;
    u32 field_28858;
    u8 padding_2885c[12];
    u32 field_28868;
    u32 field_2886c;
    u32 field_28870;
    u32 field_28874;
    u8 field_28878;
    u8 padding_28879[779];
    u8 field_28b84;
    u8 padding_28b85[403];
    u32 field_28d18;
    u8 padding_28d1c[4];
    u32 field_28d20;
};
extern s32 * GetTransferMessageBuffer(void *, s32);
extern s32 ForwardConnectionCommand(struct Data_ForwardConnectionCommand_arg0_field0 **, M2C_UNK *, u8 *, M2C_UNK *, s32, void *, void **, s32, void *);
extern s32 ValidateRecordChecksum(struct Data_ValidateRecordChecksum_arg0 *, void *);
extern s32 IsValidArchiveHeader(struct Data_IsValidArchiveHeader_arg0 *);
extern s32 strcmp(s8 *, s8 *);
extern s32 DaysBetweenTransferDates(s32, s32);
extern s32 IsTransferRecordSetEmpty(void);
extern s32 HasTransferRecordName_021efb34(s32);
extern s32 HasTransferRecordName_021efb78(void *);
extern s32 HasMatchingTransferRecord(void *);
extern s32 ProcessLastTransferEntry(s32);
extern s32 GetTransferEntryCappedCounter(void *);
extern s32 CanShowTransferEntry(void *);
extern s32 GetActiveTransferEntry(void);
extern s32 MarkTransferPromptRequestAndCheckIdle(void *);
extern s32 TryOpenTransferPrompt(struct Data_func_ov005_022005a0_arg0 *, s32, s32, s32);
extern s32 DisableAllTransferSlots(s32);
extern s32 FindTransferRecordSlot(struct Data_func_ov005_02202ae0_arg0 *, s32, struct Data_func_ov005_02202ae0_arg2 *, u32 *);
extern s32 IsTransferWidgetInactive(struct Data_func_ov005_02202b90_arg0 *);
extern s8 * ExpandTextMarkers(struct Data_ExpandTextMarkers_arg0 *, s8 *);
extern struct Data_GetMessageString_result * GetMessageString(M2C_UNK *, s32);
extern struct Data_GetTransferContext_020263b8_result_field0 ** GetTransferContext_020263b8(void);
extern struct Data_func_ov005_021ed528_result * GetTransferRecordInPair(void *, s32, s32);
extern struct Data_func_ov005_021fc8ec_result * SelectTransferDialogSprites(void *, u32);
extern u32 SetMessageArg(u32, u32, u32);
extern u32 GetCappedSceneCounter(s32);
extern u8 target_020c94f4[];
extern u8 target_021a2760[];
extern u8 target_021a2b80[];
extern u8 target_021a2b90[];
extern u8 target_021a2bb8[];
extern u8 target_021a2bd0[];
extern u8 target_02203928[];
extern u8 target_02203b20[];
extern u8 target_02203b28[];
extern u8 target_02203b38[];
extern u8 target_02203b5c[];
extern u8 target_02204fa0[];
extern u8 target_02205220[];
extern u8 target_02205238[];
extern u8 target_022056f8[];
extern u8 target_02205740[];
extern u8 target_022057a0[];
extern u8 target_02205fa0[];
extern u8 target_02206330[];
extern void CopyTilesWithDefault(struct Data_CopyTilesWithDefault_arg0 *, s32, s32);
extern void SetSpriteAnimationIndex(struct Data_SetSpriteAnimationIndex_arg0 *, s16);
extern void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
extern void RestartControlAnimation(struct Data_RestartControlAnimation_arg0 *, u16);
extern void Transfer_Call02022294(s32 *);
extern void Transfer_Call02022360(s32 *);
extern void ConfigurePromptActions_02038290(struct Data_ConfigurePromptActions_02038290_arg0 *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void ConfigurePromptWindow_020386ec(struct Data_ConfigurePromptWindow_020386ec_arg0 *, void *, s32, s32);
extern void MemFill32_0209561c(u32, s32, u32);
extern void MemClear(s8 *, s32);
extern void ParseTransferDate(s32 *, s32 *, s32 *, s8 *);
extern void ParseTransferRecordNumber(s8 *);
extern void FormatTransferNumber(s8 *, s32, u32, s32, s32, s32);
extern void UpdateTransferRecordValue();
extern void LoadTransferScreenAssets(struct Data_func_ov005_021ef884_arg0 *, s32, s32);
extern void ParseDateAndCheckTransferRecord(s32, void *);
extern void ParseTransferDatesInRange(s32 *, s32 *);
extern void GetTransferTimeRemaining(u32, s32 *, s32 *, s32 *, s32 *);
extern void ReadTransferDateField(u32, s32 *, s32 *, s32 *, s32 *);
extern void InitFourSlotsInvalid(s32, s32);
extern void ProcessTransferStateTable(struct Data_func_ov005_021efea0_arg0 *, s32);
extern void ValidateTransferRecordBuffers(struct Data_func_ov005_021f007c_arg0 *, void *, u8 *, u8 *, s32);
extern void DrawTransferRecordDates(struct Data_func_ov005_021f031c_arg0 *, u32, s32 *, s32);
extern void DrawTransferTimeRemaining(struct Data_func_ov005_021f0680_arg0 *, s32 *);
extern void UpdateTransferButton12Enabled(struct Data_func_ov005_021f1550_arg0 *, s32);
extern void ResetTransferRecordWidgetPair(struct Data_func_ov005_021f15b0_arg0 *);
extern void SetTransferDialogTextForRecords(struct Data_func_ov005_021f15f4_arg0 *);
extern void RefreshTransferRecordList(struct Data_func_ov005_021f43c0_arg0 *, s32);
extern void SetTransferBrowserControlsVisibility(struct Data_func_ov005_021f46a4_arg0 *);
extern void ConfigureTransferSelectionBindings(struct Data_func_ov005_021f9d50_arg0 *, s32, s32, s32, u8, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void ConfigureTransferSceneLayers(struct Data_func_ov005_021fa5b0_arg0 *, s32);
extern void ShowTransferModePanelLayout(struct Data_func_ov005_021fa784_arg0 *, u32);
extern void ShowTransferSelectionPreview(struct Data_func_ov005_021fae40_arg0 *, s32, s8, s8);
extern void SetTransferPanelCallback(struct Data_func_ov005_021fbcd8_arg0 *, s8, s32, s32);
extern void SetTransferPromptCallback(struct Data_func_ov005_021fc004_arg0 *, s32, s32, s32);
extern void StartAlternateTransferPromptAction(struct Data_func_ov005_021fc350_arg0 *, s32, s32);
extern void SetTransferDialogText(struct Data_func_ov005_021fc71c_arg0 *, s8 *, s32);
extern void ShowTransferMenuPrompt(struct Data_func_ov005_021fcb2c_arg0 *, s8 *, struct Data_func_ov005_021fcb2c_arg2 *, void *);
extern void QueueTransferPromptCallbacks(struct Data_func_ov005_022007c8_arg0 *, s32, s32, s32, s32);
extern int GetTransferRecordDateAndApply(s32, s32);
extern int GetTransferRecordDateAndApplyAlt(s32, s32);
extern void SetTransferSlotEnabled(s32, s32, s32, s32);
extern void DrawSceneText_02201974(struct Data_func_ov005_02201974_arg0 *, M2C_UNK *, s32, s32, s32, u8);
extern void RefreshTransferPanelEntrySprites(struct Data_func_ov005_02201b00_arg0 *, struct Data_func_ov005_02201b00_arg1 *, s32, s32);
extern void SetTransferPromptEnabled(struct Data_func_ov005_02201bec_arg0 *, s32, s8);
extern void SetTransferSelectionPreview(struct Data_func_ov005_02201e48_arg0 *, s32, s32, u32);
extern void SetTransferWidgetAnimations(struct Data_func_ov005_022025a8_arg0 *, u32);
extern void ConfigureTransferTransition(struct Data_func_ov005_0220276c_arg0 *, s32, u8, u8, s32);
extern void StartTransferPromptAnimation(struct Data_func_ov005_02202800_arg0 *, s32, s32);
extern void LoadTransferRecordData(struct Data_func_ov005_02202a90_arg0 *, s32, s32);
extern void UpdateTransferNumberWidgets(struct Data_func_ov005_02202f1c_arg0 *, s32);
extern void ShowTransferModeIndicator(struct Data_func_ov005_0220356c_arg0 *, s32, s32);

void ValidateAndLoadTransferRecords(struct Data_func_ov005_021f01d0_arg0 *arg0,int arg1,int arg2,schar *arg3,
                        schar *arg4,int arg5,schar *arg6,schar *arg7,schar *arg8)

{
  bool bVar1;
  bool bVar2;
  struct Data_func_ov005_021f01d0_arg0 *pDVar3;
  struct Data_ValidateRecordChecksum_arg0 *arg0_00;
  int iVar4;
  
  for (; arg1 < arg2; arg1 = arg1 + 1) {
    arg4[arg1] = '\0';
    bVar1 = false;
if (arg7 != 0) bVar1 = (GetTransferRecordDateAndApply((int)arg0,(int)(arg7 + arg1 * 3)) == 0);
    if (((!bVar1) && (arg8 != (schar *)0x0)) &&
       (GetTransferRecordDateAndApplyAlt((int)arg0,(int)(arg8 + arg1 * 3)) == 0)) {
      bVar1 = true;
    }
    if (!bVar1) {
      bVar2 = false;
      arg0_00 = (struct Data_ValidateRecordChecksum_arg0 *)(arg5 + arg1 * 0x100);
      iVar4 = IsValidArchiveHeader((struct Data_IsValidArchiveHeader_arg0 *)arg0_00);
      if ((iVar4 != 0) && (iVar4 = ValidateRecordChecksum(arg0_00,arg0[1].padding_2530 + 0xf5a8), iVar4 != 0)
         ) {
        bVar2 = true;
      }
      if (!bVar2) {
        bVar1 = true;
      }
    }
    if (arg6 != (schar *)0x0) {
      if (bVar1) {
        InitFourSlotsInvalid((int)arg0,(int)(arg6 + arg1 * 0x10));
      }
      else {
        ProcessTransferStateTable((struct Data_func_ov005_021efea0_arg0 *)arg0,(int)(arg6 + arg1 * 0x10));
      }
    }
    if (bVar1) {
      arg3[arg1] = '\x02';
    }
    else {
      arg3[arg1] = '\x01';
      iVar4 = FindTransferRecordSlot((struct Data_func_ov005_02202ae0_arg0 *)arg0,0,
                                  (struct Data_func_ov005_02202ae0_arg2 *)(arg5 + arg1 * 0x100),(uint *)0x0
                                 );
      arg4[arg1] = (schar)iVar4;
    }
  }
  return;
}
