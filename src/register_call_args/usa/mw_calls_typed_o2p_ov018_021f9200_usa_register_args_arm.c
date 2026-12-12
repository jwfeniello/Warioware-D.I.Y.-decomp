/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectSongGeneratorOptionButton3 ov018_021f9200_usa_register_args
#define SetEntryAnimation target_02011960_a3
#define PlaySoundEffect target_02005ba4_a0
#define MoveSpriteToObjectPos target_0200f144_a4
#define DestructWidgetList_02012908 target_02012908_a1
#define DestroySceneObject target_02045da8_a1
#define DestructTextPanel target_02046c20_a1
#define GetArrangementBarX target_021f44b0_a1
#define NextMicrogameRandomValue target_01ff8024_a1
#define LoadTwoResources target_0200136c_a1
#define DestroySoundHandle target_02005b70
#define DestroyMemberAt20 target_0200cd04_a1
#define ConstructMenuControlBase target_0200fe84_a1
#define AttachSpriteWidgetToVector target_020114b0_a8
#define DestructWidget_02012898 target_02012898
#define DynamicCast target_020b6384_a4
#define IsSoundPatternInactive_021ed3c8 target_021ed3c8_a2
#define GetCurrentSoundSelectionValue target_021f78e4_a1
#define IsArrangementMode5 target_021f7928_a1
#define IsArrangementMode1 target_021f7940_a1
#define HasActiveSoundPattern target_021f7958_a1
#define BuildGeneratorMelodicPhrase target_021fa5a8_a4
#define GetMessageString target_0200c3cc_a2
#define GetArrayElement16 target_02088374_a2
#define _s32_div_f target_020b3f68_a2
#define RuntimeU32Div target_020b4174_a2
#define GetCurrentSoundSelectionByte target_021f78a0_a1
#define DestructImageBuffer target_01ff81fc_a1
#define DestructImageBufferC target_02008c44_a1
#define ConstructMenuControlBaseB target_0200feb4_a1
#define ConstructWidgetList_02011758 target_02011758
#define DestructSceneControlBaseMembers target_0203553c_a2
#define DestructInstrumentPickerPanel target_021e0a34_a1
#define OperatorDelete_02002878 target_02002878_a0
#define ConstructSceneControlBase target_02008c18_a1
#define CopyTilemapRectangle target_0200906c_a8
#define LoadScreenTilemap target_02009380_a4
#define SetSpriteAnimationIndex target_0200aa2c_a2
#define StartWidgetMotion target_0200d78c_a7
#define UpdateAnimationTimer target_0200d814_a1
#define EnableButtonAndRefresh target_0200e47c_a1
#define SetControlVisibility target_0200ea20_a2
#define MoveWidgetToAbsolutePositionAlt target_0200f084_a5
#define AttachChildToVector_02010eb0 target_02010eb0_a2
#define InitTempoTiming target_020346e8_a2
#define ConfigurePromptActions_02038290 target_02038290_a16
#define HideTransferPromptControls target_020387d4_a0
#define SetSelectionPromptLayout target_02038880_a17
#define MemCopyAsm target_020956d8_a3
#define ConstructArrayElements target_020b5f70_a5
#define DestroyArray target_020b6020_a4
#define ReleaseSongArrangementResources target_021eeb3c_a1
#define RefreshArrangementBarImages target_021f3560_a1
#define UpdateTempoIndexDigits target_021f3698_a1
#define UpdatePlaybackTimeDigits target_021f374c_a1
#define UpdateSongLengthTimeDigits target_021f38f0_a1
#define UpdateSoundPatternMarker target_021f39e0_a1
#define RefreshArrangementBarControls_021f3af0 target_021f3af0_a1
#define RefreshArrangementStripPositions target_021f3c7c_a1
#define UpdateArrangementPreviewPlayback target_021f3d84_a1
#define UpdateSoundPatternHighlights target_021f4510_a1
#define SaveSongUndoSnapshotNoAnim target_021f4620_a1
#define RestoreSoundEditorSnapshot target_021f4778_a1
#define RefreshSoundPatternView_021f4af8 target_021f4af8_a3
#define UpdateScrollingArrangementScore target_021f4e44_a1
#define UpdateScrollingScoreNotes target_021f574c_a1
#define DoNothing_021f5ba0 target_021f5ba0_a0
#define SelectSoundPattern target_021f6550_a2
#define BuildSoundPatternBeatMasks target_021f6f18_a1
#define UpdateTrackPlayMarker target_021f706c_a4
#define CopySoundPattern target_021f719c_a2
#define SelectSoundPanelLayout target_021f75bc_a2
#define LinkCastChildToSelfAndResetPos target_021f8604_a1
#define ShowSoundSelectionPrompt_021f8ac0 target_021f8ac0_a1
#define HideSoundOptionControls target_021f99f8_a1
#define GenerateChordSequence_021f9a60 target_021f9a60_a1
#define ChooseGeneratedRhythmPatterns target_021f9c64_a1
#define GenerateArrangementBars target_021f9cf4_a2
#define GenerateMelodyPhraseNotes target_021f9d40_a3
#define ProcessGeneratedSongTracks target_021f9ee0_a2
#define FillChordRootRhythmTrack target_021f9f20_a2
#define FillPercussionRowsForTracks target_021f9fdc_a2
#define FillSoundPercussionRows target_021fa018_a2
#define CopyPresetMelody target_021fa0c8_a2
#define CopyPresetBass target_021fa1c0_a2
#define CopyGeneratedPatternToSongRecords target_021fa2ac_a2
#define TransposeGeneratedNotes target_021fa330_a5
#define ChooseWeightedChord target_021faedc_a5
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
struct Data_InitTempoTiming_arg0 {
    u32 field_0;
    u8 padding_4[8];
    u32 field_c;
    u32 field_10;
    u32 field_14;
    u8 field_18;
};
struct Data_ConstructSceneControlBase_arg0 {
    u32 field_0;
    u32 field_4;
    u16 field_8;
    u16 field_a;
    u16 field_c;
    u16 field_e;
    u8 field_10;
};
struct Data_DestructImageBufferC_arg0 {
    u32 field_0;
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
struct Data_GetArrayElement16_result {
    u16 field_0;
    u8 padding_2[10];
    u32 field_c;
};
struct Data_GetArrayElement16_arg0 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_GetMessageString_result {
    u8 padding_0[1];
    s8 field_1;
    s8 field_2;
};
struct Data_DestroyMemberAt20_arg0 {
    u8 padding_0[32];
    u32 field_20;
    u32 field_24;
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
struct Data_MoveSpriteToObjectPos_arg0 {
    u8 padding_0[20];
    s16 field_14;
    s16 field_16;
    u8 padding_18[32];
    s16 field_38;
    s16 field_3a;
    u8 padding_3c[12];
    u32 field_48;
};
struct Data_MoveSpriteToObjectPos_arg1 {
    u8 padding_0[20];
    s16 field_14;
    s16 field_16;
    u8 padding_18[32];
    s16 field_38;
    s16 field_3a;
};
struct Data_ConstructMenuControlBaseB_arg0_field0 {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_ConstructMenuControlBaseB_arg0 {
    struct Data_ConstructMenuControlBaseB_arg0_field0 * field_0;
    u8 padding_4[192];
    u8 field_c4;
    u8 padding_c5[3];
    u32 field_c8;
    u32 field_cc;
    u32 field_d0;
    u8 field_d4;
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
struct Data_AttachChildToVector_02010eb0_arg0 {
    u8 padding_0[200];
    u32 * field_c8;
    u32 field_cc;
    u32 field_d0;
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
struct Data_DestructSceneControlBaseMembers_arg1 {
    u32 field_0;
    u8 padding_4[4];
    u32 field_8;
    u32 field_c;
    u8 padding_10[4];
    u32 field_14;
};
struct Data_DestructSceneControlBaseMembers_arg0_field38 {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_DestructSceneControlBaseMembers_arg0_field19c {
    u8 padding_0[36];
    u32 field_24;
    u8 padding_28[32];
    u32 field_48;
};
struct Data_DestructSceneControlBaseMembers_arg0_fieldedc {
    u8 padding_0[36];
    u32 field_24;
    u8 padding_28[32];
    u32 field_48;
};
struct Data_DestructSceneControlBaseMembers_arg0_field1084 {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_DestructSceneControlBaseMembers_arg0_field143c {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_DestructSceneControlBaseMembers_arg0_field1964 {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_DestructSceneControlBaseMembers_arg0_field1d1c {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_DestructSceneControlBaseMembers_arg0 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u8 padding_c[44];
    struct Data_DestructSceneControlBaseMembers_arg0_field38 * field_38;
    u8 padding_3c[196];
    u32 field_100;
    u32 field_104;
    u8 padding_108[8];
    u32 field_110;
    u32 field_114;
    u8 padding_118[8];
    u32 * field_120;
    u8 padding_124[4];
    u32 * field_128;
    u8 padding_12c[112];
    struct Data_DestructSceneControlBaseMembers_arg0_field19c * field_19c;
    u8 padding_1a0[196];
    u32 field_264;
    u32 field_268;
    u8 padding_26c[2652];
    u32 field_cc8;
    u32 field_ccc;
    u8 padding_cd0[116];
    u32 * field_d44;
    u8 padding_d48[72];
    u32 field_d90;
    u32 field_d94;
    u8 padding_d98[116];
    u32 * field_e0c;
    u8 padding_e10[72];
    u32 field_e58;
    u32 field_e5c;
    u8 padding_e60[116];
    u32 * field_ed4;
    u8 padding_ed8[4];
    struct Data_DestructSceneControlBaseMembers_arg0_fieldedc * field_edc;
    u8 padding_ee0[212];
    u32 field_fb4;
    u32 field_fb8;
    u8 padding_fbc[32];
    u32 field_fdc;
    u32 field_fe0;
    u8 padding_fe4[32];
    u32 field_1004;
    u32 field_1008;
    u8 padding_100c[32];
    u32 field_102c;
    u32 field_1030;
    u8 padding_1034[72];
    u32 field_107c;
    u32 field_1080;
    struct Data_DestructSceneControlBaseMembers_arg0_field1084 * field_1084;
    u8 padding_1088[948];
    struct Data_DestructSceneControlBaseMembers_arg0_field143c * field_143c;
    u8 padding_1440[1316];
    struct Data_DestructSceneControlBaseMembers_arg0_field1964 * field_1964;
    u8 padding_1968[948];
    struct Data_DestructSceneControlBaseMembers_arg0_field1d1c * field_1d1c;
    u8 padding_1d20[1360];
    u32 field_2270;
    u8 padding_2274[200];
    u32 field_233c;
    u32 field_2340;
    u32 field_2344;
    u32 field_2348;
    u32 field_234c;
    u8 padding_2350[20];
    u32 field_2364;
    u32 field_2368;
    u32 field_236c;
    u32 field_2370;
    u32 field_2374;
    u8 padding_2378[20];
    u32 field_238c;
    u32 field_2390;
    u16 field_2394;
    u16 field_2396;
    u16 field_2398;
    u8 padding_239a[78];
    u32 field_23e8;
    u32 field_23ec;
    u32 field_23f0;
    u32 field_23f4;
    u32 field_23f8;
    u8 padding_23fc[20];
    u32 field_2410;
    u32 field_2414;
    u16 field_2418;
    u16 field_241a;
    u16 field_241c;
    u8 padding_241e[50];
    u32 field_2450;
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
struct Data_DestroySceneObject_arg0 {
    u32 field_0;
    u8 padding_4[64];
    u32 field_44;
    u32 field_48;
    u8 padding_4c[116];
    u32 * field_c0;
};
struct Data_DestructTextPanel_arg0_field0 {
    u8 padding_0[36];
    u32 field_24;
    u8 padding_28[32];
    u32 field_48;
};
struct Data_DestructTextPanel_arg0 {
    struct Data_DestructTextPanel_arg0_field0 * field_0;
    u8 padding_4[196];
    u32 field_c8;
    u32 field_cc;
    u8 padding_d0[24];
    u32 field_e8;
    u32 field_ec;
    u32 field_f0;
    u32 field_f4;
    u32 field_f8;
    u8 padding_fc[516];
    u32 * field_300;
    u8 padding_304[4];
    u32 field_308;
};
struct Data_func_ov018_021e0a34_arg0_field0 {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_func_ov018_021e0a34_arg0_field380 {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_func_ov018_021e0a34_arg0_field3dd8 {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_func_ov018_021e0a34_arg0 {
    struct Data_func_ov018_021e0a34_arg0_field0 * field_0;
    u8 padding_4[196];
    u32 field_c8;
    u32 field_cc;
    u8 padding_d0[8];
    u32 field_d8;
    u32 field_dc;
    u8 padding_e0[32];
    u32 field_100;
    u32 field_104;
    u8 padding_108[32];
    u32 field_128;
    u32 field_12c;
    u8 padding_130[592];
    struct Data_func_ov018_021e0a34_arg0_field380 * field_380;
    u8 padding_384[196];
    u32 field_448;
    u32 field_44c;
    u8 padding_450[14728];
    struct Data_func_ov018_021e0a34_arg0_field3dd8 * field_3dd8;
    u8 padding_3ddc[196];
    u32 field_3ea0;
    u32 field_3ea4;
    u8 padding_3ea8[17336];
    u32 * field_8260;
};
struct Data_func_ov018_021f7b48_arg0_field0 {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_func_ov018_021f7b48_arg0_field104 {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_func_ov018_021f7b48_arg0_field1dc {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_func_ov018_021f7b48_arg0_field9e4 {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_func_ov018_021f7b48_arg0_field135c {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_func_ov018_021f7b48_arg0_field2124 {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_func_ov018_021f7b48_arg0_field264c {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_func_ov018_021f7b48_arg0_field2b74 {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_func_ov018_021f7b48_arg0 {
    struct Data_func_ov018_021f7b48_arg0_field0 * field_0;
    u8 padding_4[196];
    u32 field_c8;
    u32 field_cc;
    u32 field_d0;
    u8 field_d4;
    u8 padding_d5[3];
    u32 field_d8;
    u32 field_dc;
    u16 field_e0;
    u16 field_e2;
    u8 padding_e4[4];
    u32 field_e8;
    u32 field_ec;
    u32 field_f0;
    u16 field_f4;
    u16 field_f6;
    u16 field_f8;
    u16 field_fa;
    u8 field_fc;
    u8 padding_fd[3];
    u32 field_100;
    struct Data_func_ov018_021f7b48_arg0_field104 * field_104;
    u8 padding_108[196];
    u32 field_1cc;
    u32 field_1d0;
    u32 field_1d4;
    u8 field_1d8;
    u8 padding_1d9[3];
    struct Data_func_ov018_021f7b48_arg0_field1dc * field_1dc;
    u8 padding_1e0[196];
    u32 field_2a4;
    u32 field_2a8;
    u32 field_2ac;
    u8 field_2b0;
    u8 padding_2b1[1843];
    struct Data_func_ov018_021f7b48_arg0_field9e4 * field_9e4;
    u8 padding_9e8[196];
    u32 field_aac;
    u32 field_ab0;
    u32 field_ab4;
    u8 field_ab8;
    u8 padding_ab9[2211];
    struct Data_func_ov018_021f7b48_arg0_field135c * field_135c;
    u8 padding_1360[196];
    u32 field_1424;
    u32 field_1428;
    u32 field_142c;
    u8 field_1430;
    u8 padding_1431[3315];
    struct Data_func_ov018_021f7b48_arg0_field2124 * field_2124;
    u8 padding_2128[196];
    u32 field_21ec;
    u32 field_21f0;
    u32 field_21f4;
    u8 field_21f8;
    u8 padding_21f9[1107];
    struct Data_func_ov018_021f7b48_arg0_field264c * field_264c;
    u8 padding_2650[196];
    u32 field_2714;
    u32 field_2718;
    u32 field_271c;
    u8 field_2720;
    u8 padding_2721[1107];
    struct Data_func_ov018_021f7b48_arg0_field2b74 * field_2b74;
    u8 padding_2b78[196];
    u32 field_2c3c;
    u32 field_2c40;
    u32 field_2c44;
    u8 field_2c48;
    u8 padding_2c49[2219];
    u32 field_34f4;
    u32 field_34f8;
    u32 field_34fc;
    u32 field_3500;
    u32 field_3504;
    u32 field_3508;
    u8 padding_350c[1];
    u8 field_350d;
    u8 field_350e;
    u8 field_350f;
    u8 field_3510;
    u8 padding_3511[8];
    u8 field_3519;
    u8 field_351a;
    u8 field_351b;
    u8 padding_351c[56];
    u8 field_3554;
    u8 field_3555;
    u8 padding_3556[10];
    u32 field_3560;
    u32 field_3564;
    u32 field_3568;
    u32 field_356c;
    u8 padding_3570[16];
    u32 field_3580;
    u32 field_3584;
    u32 field_3588;
    u32 field_358c;
};
struct Data_func_ov018_021f8570_arg0 {
    u8 padding_0[8];
    u32 * field_8;
    u8 padding_c[214];
    u16 field_e2;
    u8 padding_e4[4];
    u32 field_e8;
    u8 padding_ec[20];
    u32 field_100;
    u8 padding_104[248];
    u8 field_1fc;
    u8 field_1fd;
    u8 padding_1fe[13038];
    u32 field_34ec;
    s32 field_34f0;
};
struct Data_func_ov018_021eeb3c_arg0_field38 {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_func_ov018_021eeb3c_arg0_field19c {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_func_ov018_021eeb3c_arg0_fieldedc {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_func_ov018_021eeb3c_arg0 {
    u8 padding_0[56];
    struct Data_func_ov018_021eeb3c_arg0_field38 * field_38;
    u8 padding_3c[212];
    u32 field_110;
    u32 field_114;
    u8 padding_118[132];
    struct Data_func_ov018_021eeb3c_arg0_field19c * field_19c;
    u8 padding_1a0[3388];
    struct Data_func_ov018_021eeb3c_arg0_fieldedc * field_edc;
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
    u8 padding_239a[302];
    u32 field_24c8;
    u32 field_24cc;
    u8 padding_24d0[12];
    u32 field_24dc;
    u32 field_24e0;
    u32 field_24e4;
    u32 field_24e8;
    u8 padding_24ec[24];
    u32 field_2504;
    u16 field_2508;
    u16 field_250a;
    u16 field_250c;
    u8 padding_250e[10];
    u32 field_2518;
    u16 field_251c;
    u16 field_251e;
    u16 field_2520;
    u8 padding_2522[10];
    u32 field_252c;
    u16 field_2530;
    u16 field_2532;
    u16 field_2534;
    u8 padding_2536[10];
    u32 field_2540;
    u16 field_2544;
    u16 field_2546;
    u16 field_2548;
    u8 padding_254a[10];
    u32 field_2554;
    u16 field_2558;
    u16 field_255a;
    u16 field_255c;
    u8 padding_255e[10];
    u32 field_2568;
    u16 field_256c;
    u16 field_256e;
    u16 field_2570;
};
struct Data_func_ov018_021f3560_arg0 {
    u8 padding_0[43384];
    u32 field_a978;
    u32 field_a97c;
    u8 padding_a980[112];
    u32 field_a9f0;
    u8 padding_a9f4[12];
    u32 field_aa00;
    u8 padding_aa04[72];
    s16 field_aa4c;
    u8 padding_aa4e[154];
    u32 field_aae8;
    u32 field_aaec;
    u8 padding_aaf0[112];
    u32 field_ab60;
    u8 padding_ab64[12];
    u32 field_ab70;
    u8 padding_ab74[72];
    s16 field_abbc;
    u8 padding_abbe[23874];
    s16 field_10900;
    s16 field_10902;
    u8 padding_10904[32];
    s16 field_10924;
    s16 field_10926;
    u8 padding_10928[12];
    u32 field_10934;
    u8 padding_10938[48276];
    u32 field_1c5cc;
};
struct Data_func_ov018_021f3698_arg0_fieldb368 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov018_021f3698_arg0_fieldb4d8 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov018_021f3698_arg0 {
    u8 padding_0[45732];
    u8 field_b2a4;
    u8 field_b2a5;
    u8 padding_b2a6[194];
    struct Data_func_ov018_021f3698_arg0_fieldb368 * field_b368;
    u8 padding_b36c[12];
    u32 field_b378;
    u8 padding_b37c[72];
    s16 field_b3c4;
    u8 padding_b3c6[274];
    struct Data_func_ov018_021f3698_arg0_fieldb4d8 * field_b4d8;
    u8 padding_b4dc[12];
    u32 field_b4e8;
    u8 padding_b4ec[72];
    s16 field_b534;
    u8 padding_b536[69782];
    u32 field_1c5cc;
};
struct Data_func_ov018_021f374c_arg0_field18890 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov018_021f374c_arg0_field18a00 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov018_021f374c_arg0_field18b70 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov018_021f374c_arg0 {
    u8 padding_0[100496];
    struct Data_func_ov018_021f374c_arg0_field18890 * field_18890;
    u8 padding_18894[12];
    u32 field_188a0;
    u8 padding_188a4[72];
    s16 field_188ec;
    u8 padding_188ee[274];
    struct Data_func_ov018_021f374c_arg0_field18a00 * field_18a00;
    u8 padding_18a04[12];
    u32 field_18a10;
    u8 padding_18a14[72];
    s16 field_18a5c;
    u8 padding_18a5e[274];
    struct Data_func_ov018_021f374c_arg0_field18b70 * field_18b70;
    u8 padding_18b74[12];
    u32 field_18b80;
    u8 padding_18b84[72];
    s16 field_18bcc;
    u8 padding_18bce[14846];
    u32 field_1c5cc;
    u8 padding_1c5d0[40];
    u32 field_1c5f8;
};
struct Data_func_ov018_021f38f0_arg0_field18ce0 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov018_021f38f0_arg0_field18e50 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov018_021f38f0_arg0_field18fc0 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov018_021f38f0_arg0 {
    u8 padding_0[101600];
    struct Data_func_ov018_021f38f0_arg0_field18ce0 * field_18ce0;
    u8 padding_18ce4[12];
    u32 field_18cf0;
    u8 padding_18cf4[72];
    s16 field_18d3c;
    u8 padding_18d3e[274];
    struct Data_func_ov018_021f38f0_arg0_field18e50 * field_18e50;
    u8 padding_18e54[12];
    u32 field_18e60;
    u8 padding_18e64[72];
    s16 field_18eac;
    u8 padding_18eae[274];
    struct Data_func_ov018_021f38f0_arg0_field18fc0 * field_18fc0;
    u8 padding_18fc4[12];
    u32 field_18fd0;
    u8 padding_18fd4[72];
    s16 field_1901c;
};
struct Data_func_ov018_021f3af0_arg0 {
    u8 padding_0[45364];
    u8 field_b134;
    u8 padding_b135[1443];
    u32 field_b6d8;
    u8 padding_b6dc[220];
    u32 field_b7b8;
    u8 padding_b7bc[12];
    u32 field_b7c8;
    u8 padding_b7cc[72];
    s16 field_b814;
    u8 padding_b816[44];
    s16 field_b842;
    u8 padding_b844[32];
    u8 field_b864;
    u8 field_b865;
    u8 padding_b866[214];
    u8 field_b93c;
    u8 field_b93d;
    u8 padding_b93e[366];
    u8 field_baac;
    u8 field_baad;
    u8 padding_baae[338];
    u32 field_bc00;
    u8 padding_bc04[220];
    u32 field_bce0;
    u8 padding_bce4[12];
    u32 field_bcf0;
    u8 padding_bcf4[72];
    s16 field_bd3c;
    u8 padding_bd3e[44];
    s16 field_bd6a;
    u8 padding_bd6c[248];
    u8 field_be64;
    u8 field_be65;
    u8 padding_be66[366];
    u8 field_bfd4;
    u8 field_bfd5;
};
struct Data_func_ov018_021f44b0_arg0 {
    u8 padding_0[116172];
    u32 field_1c5cc;
};
struct Data_func_ov018_021f5fec_arg0_field184d8 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov018_021f5fec_arg0_field18648 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov018_021f5fec_arg0 {
    u8 padding_0[55112];
    u16 field_d748;
    u8 padding_d74a[378];
    u8 field_d8c4;
    u8 field_d8c5;
    u8 padding_d8c6[354];
    u16 field_da28;
    u16 field_da2a;
    u8 padding_da2c[198];
    u8 field_daf2;
    u8 padding_daf3[165];
    u16 field_db98;
    u16 field_db9a;
    u8 padding_db9c[198];
    u8 field_dc62;
    u8 padding_dc63[165];
    u16 field_dd08;
    u16 field_dd0a;
    u8 padding_dd0c[42214];
    u8 field_181f2;
    u8 padding_181f3[367];
    u8 field_18362;
    u8 padding_18363[165];
    u16 field_18408;
    u8 padding_1840a[200];
    u8 field_184d2;
    u8 padding_184d3[5];
    struct Data_func_ov018_021f5fec_arg0_field184d8 * field_184d8;
    u8 padding_184dc[12];
    u32 field_184e8;
    u8 padding_184ec[72];
    s16 field_18534;
    u8 padding_18536[268];
    u8 field_18642;
    u8 padding_18643[5];
    struct Data_func_ov018_021f5fec_arg0_field18648 * field_18648;
    u8 padding_1864c[12];
    u32 field_18658;
    u8 padding_1865c[72];
    s16 field_186a4;
    u8 padding_186a6[490];
    u32 field_18890;
    u8 padding_18894[12];
    u32 field_188a0;
    u8 padding_188a4[72];
    s16 field_188ec;
    u8 padding_188ee[274];
    u32 field_18a00;
    u8 padding_18a04[12];
    u32 field_18a10;
    u8 padding_18a14[72];
    s16 field_18a5c;
    u8 padding_18a5e[274];
    u32 field_18b70;
    u8 padding_18b74[12];
    u32 field_18b80;
    u8 padding_18b84[72];
    s16 field_18bcc;
    u8 padding_18bce[14846];
    u32 field_1c5cc;
    u8 field_1c5d0;
    u8 padding_1c5d1[1];
    u8 field_1c5d2;
    u8 padding_1c5d3[17];
    u32 field_1c5e4;
    u32 field_1c5e8;
    u32 field_1c5ec;
    u32 field_1c5f0;
    u32 field_1c5f4;
    u32 field_1c5f8;
    u8 field_1c5fc;
    u8 padding_1c5fd[3];
    u32 field_1c600;
    u8 padding_1c604[988];
    u32 field_1c9e0;
    u8 padding_1c9e4[16392];
    u32 field_209ec;
    u8 padding_209f0[92];
    u32 field_20a4c;
    u32 field_20a50;
    u32 field_20a54;
    u32 field_20a58;
    u32 field_20a5c;
    u32 field_20a60;
};
struct Data_func_ov018_021f635c_arg0 {
    u32 field_0;
    u8 padding_4[55108];
    u16 field_d748;
    u8 padding_d74a[10];
    u8 field_d754;
    u8 field_d755;
    u8 padding_d756[366];
    u8 field_d8c4;
    u8 field_d8c5;
    u8 padding_d8c6[354];
    s16 field_da28;
    u8 padding_da2a[22];
    u8 field_da40;
    u8 padding_da41[27];
    u32 field_da5c;
    u8 padding_da60[152];
    u32 field_daf8;
    u8 padding_dafc[12];
    u32 field_db08;
    u8 padding_db0c[72];
    s16 field_db54;
    u8 padding_db56[66];
    u16 field_db98;
    u8 padding_db9a[22];
    u8 field_dbb0;
    u8 padding_dbb1[27];
    u32 field_dbcc;
    u8 padding_dbd0[152];
    u32 field_dc68;
    u8 padding_dc6c[12];
    u32 field_dc78;
    u8 padding_dc7c[72];
    s16 field_dcc4;
    u8 padding_dcc6[66];
    u16 field_dd08;
    u8 padding_dd0a[10];
    u8 field_dd14;
    u8 padding_dd15[42211];
    u32 field_181f8;
    u8 padding_181fc[12];
    u32 field_18208;
    u8 padding_1820c[72];
    s16 field_18254;
    u8 padding_18256[274];
    u32 field_18368;
    u8 padding_1836c[12];
    u32 field_18378;
    u8 padding_1837c[72];
    s16 field_183c4;
    u8 padding_183c6[66];
    u16 field_18408;
    u8 padding_1840a[206];
    u32 field_184d8;
    u8 padding_184dc[12];
    u32 field_184e8;
    u8 padding_184ec[72];
    s16 field_18534;
    u8 padding_18536[274];
    u32 field_18648;
    u8 padding_1864c[12];
    u32 field_18658;
    u8 padding_1865c[72];
    s16 field_186a4;
    u8 padding_186a6[490];
    u32 field_18890;
    u8 padding_18894[12];
    u32 field_188a0;
    u8 padding_188a4[72];
    s16 field_188ec;
    u8 padding_188ee[274];
    u32 field_18a00;
    u8 padding_18a04[12];
    u32 field_18a10;
    u8 padding_18a14[72];
    s16 field_18a5c;
    u8 padding_18a5e[274];
    u32 field_18b70;
    u8 padding_18b74[12];
    u32 field_18b80;
    u8 padding_18b84[72];
    s16 field_18bcc;
    u8 padding_18bce[12674];
    u32 field_1bd50;
    u8 padding_1bd54[2168];
    u32 field_1c5cc;
    u8 field_1c5d0;
    u8 padding_1c5d1[1];
    u8 field_1c5d2;
    u8 field_1c5d3;
    u8 padding_1c5d4[16];
    u32 field_1c5e4;
    u32 field_1c5e8;
    u32 field_1c5ec;
    s32 field_1c5f0;
    s32 field_1c5f4;
    s32 field_1c5f8;
    u8 field_1c5fc;
    u8 padding_1c5fd[3];
    u32 field_1c600;
    u8 padding_1c604[17384];
    u32 field_209ec;
    u8 padding_209f0[92];
    u32 field_20a4c;
    u32 field_20a50;
    u32 field_20a54;
    u32 field_20a58;
    u32 field_20a5c;
    u32 field_20a60;
};
struct Data_func_ov018_021f6550_arg0 {
    u8 padding_0[55112];
    u16 field_d748;
    u8 padding_d74a[10];
    u8 field_d754;
    u8 field_d755;
    u8 padding_d756[366];
    u8 field_d8c4;
    u8 field_d8c5;
    u8 padding_d8c6[354];
    s16 field_da28;
    u16 field_da2a;
    u8 padding_da2c[364];
    u16 field_db98;
    u16 field_db9a;
    u8 padding_db9c[364];
    u16 field_dd08;
    u16 field_dd0a;
    u8 padding_dd0c[43908];
    u32 field_18890;
    u8 padding_18894[12];
    u32 field_188a0;
    u8 padding_188a4[72];
    s16 field_188ec;
    u8 padding_188ee[274];
    u32 field_18a00;
    u8 padding_18a04[12];
    u32 field_18a10;
    u8 padding_18a14[72];
    s16 field_18a5c;
    u8 padding_18a5e[274];
    u32 field_18b70;
    u8 padding_18b74[12];
    u32 field_18b80;
    u8 padding_18b84[72];
    s16 field_18bcc;
    u8 padding_18bce[14846];
    u32 field_1c5cc;
    u8 field_1c5d0;
    u8 padding_1c5d1[1];
    u8 field_1c5d2;
    u8 padding_1c5d3[17];
    u32 field_1c5e4;
    u8 padding_1c5e8[8];
    u32 field_1c5f0;
    u32 field_1c5f4;
    u32 field_1c5f8;
    u8 field_1c5fc;
    u8 padding_1c5fd[3];
    u32 field_1c600;
    u8 padding_1c604[17384];
    u32 field_209ec;
};
struct Data_func_ov018_021f66a4_arg0 {
    u8 padding_0[43092];
    u8 field_a854;
    u8 field_a855;
    u8 padding_a856[290];
    u32 field_a978;
    u32 field_a97c;
    u8 padding_a980[112];
    u32 field_a9f0;
    u8 padding_a9f4[12];
    u32 field_aa00;
    u8 padding_aa04[72];
    s16 field_aa4c;
    u8 padding_aa4e[154];
    u32 field_aae8;
    u32 field_aaec;
    u8 padding_aaf0[112];
    u32 field_ab60;
    u8 padding_ab64[12];
    u32 field_ab70;
    u8 padding_ab74[72];
    s16 field_abbc;
    u8 padding_abbe[814];
    u8 field_aeec;
    u8 field_aeed;
    u8 padding_aeee[570];
    s16 field_b128;
    s16 field_b12a;
    u8 padding_b12c[8];
    u8 field_b134;
    u8 padding_b135[23];
    s16 field_b14c;
    s16 field_b14e;
    u8 padding_b150[12];
    u32 field_b15c;
    u8 padding_b160[1400];
    u32 field_b6d8;
    u8 padding_b6dc[24];
    u8 field_b6f4;
    u8 padding_b6f5[195];
    u32 field_b7b8;
    u8 padding_b7bc[12];
    u32 field_b7c8;
    u8 padding_b7cc[72];
    s16 field_b814;
    u8 padding_b816[44];
    s16 field_b842;
    u8 padding_b844[32];
    u8 field_b864;
    u8 field_b865;
    u8 padding_b866[214];
    u8 field_b93c;
    u8 field_b93d;
    u8 padding_b93e[366];
    u8 field_baac;
    u8 field_baad;
    u8 padding_baae[338];
    u32 field_bc00;
    u8 padding_bc04[358];
    s16 field_bd6a;
    u8 padding_bd6c[248];
    u8 field_be64;
    u8 field_be65;
    u8 padding_be66[366];
    u8 field_bfd4;
    u8 field_bfd5;
    u8 padding_bfd6[2854];
    u8 field_cafc;
    u8 field_cafd;
    u8 padding_cafe[366];
    u8 field_cc6c;
    u8 field_cc6d;
    u8 padding_cc6e[15518];
    u8 field_1090c;
    u8 padding_1090d[32231];
    u8 field_186f4;
    u8 field_186f5;
    u8 padding_186f6[16086];
    u32 field_1c5cc;
};
struct Data_func_ov018_021f7338_arg0 {
    u8 padding_0[104552];
    s16 field_19868;
    s16 field_1986a;
    u8 padding_1986c[32];
    s16 field_1988c;
    s16 field_1988e;
    u8 padding_19890[12];
    u32 field_1989c;
    u8 padding_198a0[2520];
    s16 field_1a278;
    s16 field_1a27a;
    u8 padding_1a27c[32];
    s16 field_1a29c;
    s16 field_1a29e;
    u8 padding_1a2a0[12];
    u32 field_1a2ac;
    u8 padding_1a2b0[2368];
    s16 field_1abf0;
    s16 field_1abf2;
    u8 padding_1abf4[32];
    s16 field_1ac14;
    s16 field_1ac16;
    u8 padding_1ac18[12];
    u32 field_1ac24;
    u8 padding_1ac28[3104];
    s16 field_1b848;
    s16 field_1b84a;
    u8 padding_1b84c[32];
    s16 field_1b86c;
    s16 field_1b86e;
    u8 padding_1b870[12];
    u32 field_1b87c;
    u8 padding_1b880[20844];
    u32 field_209ec;
    u32 field_209f0;
    u8 padding_209f4[4];
    u32 field_209f8;
    u32 field_209fc;
};
struct Data_func_ov018_021f78a0_arg0 {
    u8 padding_0[116172];
    u32 field_1c5cc;
};
struct Data_func_ov018_021f78e4_arg0 {
    u8 padding_0[116172];
    u32 field_1c5cc;
};
struct Data_func_ov018_021f7928_arg0 {
    u8 padding_0[116172];
    u32 field_1c5cc;
};
struct Data_func_ov018_021f6f18_arg0 {
    u8 padding_0[117216];
    u32 field_1c9e0;
};
struct Data_func_ov018_021f719c_arg1 {
    u8 padding_0[272];
    u8 field_110;
};
struct Data_func_ov018_021f7940_arg0 {
    u8 padding_0[116172];
    u32 field_1c5cc;
};
struct Data_func_ov018_021f39e0_arg0 {
    u8 padding_0[55112];
    u16 field_d748;
    u8 padding_d74a[10];
    u8 field_d754;
    u8 field_d755;
    u8 padding_d756[366];
    u8 field_d8c4;
    u8 field_d8c5;
    u8 padding_d8c6[354];
    s16 field_da28;
    u8 padding_da2a[60322];
    u32 field_1c5cc;
    u8 padding_1c5d0[48];
    u32 field_1c600;
};
struct Data_func_ov018_021f3c7c_arg0 {
    u8 padding_0[43092];
    u8 field_a854;
    u8 field_a855;
    u8 padding_a856[1686];
    u8 field_aeec;
    u8 field_aeed;
    u8 padding_aeee[55302];
    u8 field_186f4;
    u8 field_186f5;
    u8 padding_186f6[16086];
    u32 field_1c5cc;
};
struct Data_func_ov018_021f3d84_arg0_field2598 {
    u8 padding_0[60];
    u8 field_3c;
};
struct Data_func_ov018_021f3d84_arg0_fielddaf8 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov018_021f3d84_arg0_fielddc68 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov018_021f3d84_arg0 {
    u32 field_0;
    u8 padding_4[9620];
    struct Data_func_ov018_021f3d84_arg0_field2598 * field_2598;
    u8 padding_259c[46236];
    u32 field_da38;
    u32 field_da3c;
    u8 field_da40;
    u8 padding_da41[7];
    u16 field_da48;
    u8 padding_da4a[2];
    u16 field_da4c;
    u16 field_da4e;
    u16 field_da50;
    u8 padding_da52[2];
    u8 field_da54;
    u8 padding_da55[7];
    u32 field_da5c;
    u8 padding_da60[152];
    struct Data_func_ov018_021f3d84_arg0_fielddaf8 * field_daf8;
    u8 padding_dafc[12];
    u32 field_db08;
    u8 padding_db0c[72];
    s16 field_db54;
    u8 padding_db56[82];
    u32 field_dba8;
    u32 field_dbac;
    u8 field_dbb0;
    u8 padding_dbb1[7];
    u16 field_dbb8;
    u8 padding_dbba[2];
    u16 field_dbbc;
    u16 field_dbbe;
    u16 field_dbc0;
    u8 padding_dbc2[2];
    u8 field_dbc4;
    u8 padding_dbc5[7];
    u32 field_dbcc;
    u8 padding_dbd0[152];
    struct Data_func_ov018_021f3d84_arg0_fielddc68 * field_dc68;
    u8 padding_dc6c[12];
    u32 field_dc78;
    u8 padding_dc7c[72];
    s16 field_dcc4;
    u8 padding_dcc6[1918];
    u8 field_e444;
    u8 field_e445;
    u8 padding_e446[194];
    u32 field_e508;
    u8 padding_e50c[12];
    u32 field_e518;
    u8 padding_e51c[72];
    s16 field_e564;
    u8 padding_e566[18314];
    u16 field_12cf0;
    u16 field_12cf2;
    u8 padding_12cf4[36956];
    u32 field_1bd50;
    u8 padding_1bd54[2168];
    u32 field_1c5cc;
    u8 field_1c5d0;
    u8 padding_1c5d1[1];
    u8 field_1c5d2;
    u8 padding_1c5d3[17];
    u32 field_1c5e4;
    u32 field_1c5e8;
    u32 field_1c5ec;
    s32 field_1c5f0;
    s32 field_1c5f4;
    u32 field_1c5f8;
    u8 field_1c5fc;
    u8 padding_1c5fd[17391];
    u32 field_209ec;
};
struct Data_func_ov018_021f4620_arg0_fieldcbc0 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov018_021f4620_arg0 {
    u8 padding_0[52160];
    struct Data_func_ov018_021f4620_arg0_fieldcbc0 * field_cbc0;
    u8 padding_cbc4[12];
    u32 field_cbd0;
    u8 padding_cbd4[72];
    s16 field_cc1c;
    u8 padding_cc1e[81354];
    u8 field_209e8;
    u8 field_209e9;
};
struct Data_func_ov018_021f4778_arg0_fieldcbc0 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov018_021f4778_arg0 {
    u8 padding_0[52160];
    struct Data_func_ov018_021f4778_arg0_fieldcbc0 * field_cbc0;
    u8 padding_cbc4[12];
    u32 field_cbd0;
    u8 padding_cbd4[72];
    s16 field_cc1c;
    u8 padding_cc1e[81354];
    u8 field_209e8;
    u8 field_209e9;
};
struct Data_func_ov018_021f47d8_arg1 {
    u8 padding_0[164];
    u32 field_a4;
    u32 field_a8;
};
struct Data_func_ov018_021f47d8_arg0 {
    u8 padding_0[45560];
    u32 field_b1f8;
    u8 padding_b1fc[12];
    u32 field_b208;
    u8 padding_b20c[72];
    s16 field_b254;
    u8 padding_b256[1170];
    u16 field_b6e8;
    u8 padding_b6ea[594];
    u8 field_b93c;
    u8 field_b93d;
    u8 padding_b93e[4738];
    u32 field_cbc0;
    u8 padding_cbc4[12];
    u32 field_cbd0;
    u8 padding_cbd4[72];
    s16 field_cc1c;
    u8 padding_cc1e[2106];
    u32 field_d458;
    u8 padding_d45c[358];
    s16 field_d5c2;
    u8 padding_d5c4[20];
    u16 field_d5d8;
    u16 field_d5da;
    u8 padding_d5dc[1112];
    u8 field_da34;
    u8 field_da35;
    u8 padding_da36[366];
    u8 field_dba4;
    u8 field_dba5;
    u8 padding_dba6[59942];
    u32 field_1c5cc;
    u8 padding_1c5d0[24];
    u32 field_1c5e8;
    u32 field_1c5ec;
    u8 padding_1c5f0[8];
    u32 field_1c5f8;
    u8 padding_1c5fc[996];
    u32 field_1c9e0;
    u8 padding_1c9e4[4];
    u16 field_1c9e8;
    u8 padding_1c9ea[16382];
    u8 field_209e8;
    u8 field_209e9;
};
struct Data_func_ov018_021f48f8_arg1 {
    u8 padding_0[164];
    u32 field_a4;
    u32 field_a8;
};
struct Data_func_ov018_021f48f8_arg0 {
    u8 padding_0[45560];
    u32 field_b1f8;
    u8 padding_b1fc[12];
    u32 field_b208;
    u8 padding_b20c[72];
    s16 field_b254;
    u8 padding_b256[1170];
    u16 field_b6e8;
    u8 padding_b6ea[594];
    u8 field_b93c;
    u8 field_b93d;
    u8 padding_b93e[4738];
    u32 field_cbc0;
    u8 padding_cbc4[12];
    u32 field_cbd0;
    u8 padding_cbd4[72];
    s16 field_cc1c;
    u8 padding_cc1e[2106];
    u32 field_d458;
    u8 padding_d45c[358];
    s16 field_d5c2;
    u8 padding_d5c4[20];
    u16 field_d5d8;
    u16 field_d5da;
    u8 padding_d5dc[1112];
    u8 field_da34;
    u8 field_da35;
    u8 padding_da36[366];
    u8 field_dba4;
    u8 field_dba5;
    u8 padding_dba6[59942];
    u32 field_1c5cc;
    u8 padding_1c5d0[24];
    u32 field_1c5e8;
    u32 field_1c5ec;
    u8 padding_1c5f0[8];
    u32 field_1c5f8;
    u8 padding_1c5fc[996];
    u32 field_1c9e0;
    u8 padding_1c9e4[8196];
    u16 field_1e9e8;
    u8 padding_1e9ea[8190];
    u8 field_209e8;
    u8 field_209e9;
};
struct Data_func_ov018_021f4a18_arg1 {
    u8 padding_0[36];
    u32 field_24;
    u32 field_28;
    u8 padding_2c[8];
    u16 field_34;
    u8 padding_36[6];
    u16 field_3c;
    u8 padding_3e[2];
    u8 field_40;
    u8 padding_41[7];
    u32 field_48;
    u8 padding_4c[88];
    u32 field_a4;
    u32 field_a8;
};
struct Data_func_ov018_021f4a18_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[47115];
    u8 field_b864;
    u8 field_b865;
    u8 padding_b866[1318];
    u8 field_bd8c;
    u8 field_bd8d;
    u8 padding_bd8e[67646];
    u32 field_1c5cc;
};
struct Data_func_ov018_021f4af8_arg0_fieldb1f8 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov018_021f4af8_arg0 {
    u8 padding_0[43384];
    u32 field_a978;
    u32 field_a97c;
    u8 padding_a980[360];
    u32 field_aae8;
    u32 field_aaec;
    u8 padding_aaf0[1800];
    struct Data_func_ov018_021f4af8_arg0_fieldb1f8 * field_b1f8;
    u8 padding_b1fc[12];
    u32 field_b208;
    u8 padding_b20c[72];
    s16 field_b254;
    u8 padding_b256[78];
    u8 field_b2a4;
    u8 field_b2a5;
    u8 padding_b2a6[194];
    u32 field_b368;
    u8 padding_b36c[12];
    u32 field_b378;
    u8 padding_b37c[72];
    s16 field_b3c4;
    u8 padding_b3c6[274];
    u32 field_b4d8;
    u8 padding_b4dc[12];
    u32 field_b4e8;
    u8 padding_b4ec[72];
    s16 field_b534;
    u8 padding_b536[434];
    u16 field_b6e8;
    u8 padding_b6ea[7534];
    u32 field_d458;
    u8 padding_d45c[220];
    u32 field_d538;
    u8 padding_d53c[12];
    u32 field_d548;
    u8 padding_d54c[72];
    s16 field_d594;
    u8 padding_d596[44];
    s16 field_d5c2;
    u8 padding_d5c4[20];
    s16 field_d5d8;
    s16 field_d5da;
    u8 padding_d5dc[32];
    s16 field_d5fc;
    s16 field_d5fe;
    u8 padding_d600[12];
    u32 field_d60c;
    u8 padding_d610[1060];
    u8 field_da34;
    u8 field_da35;
    u8 padding_da36[366];
    u8 field_dba4;
    u8 field_dba5;
    u8 padding_dba6[11610];
    u16 field_10900;
    u16 field_10902;
    u8 padding_10904[32652];
    u32 field_18890;
    u8 padding_18894[12];
    u32 field_188a0;
    u8 padding_188a4[72];
    s16 field_188ec;
    u8 padding_188ee[274];
    u32 field_18a00;
    u8 padding_18a04[12];
    u32 field_18a10;
    u8 padding_18a14[72];
    s16 field_18a5c;
    u8 padding_18a5e[274];
    u32 field_18b70;
    u8 padding_18b74[12];
    u32 field_18b80;
    u8 padding_18b84[72];
    s16 field_18bcc;
    u8 padding_18bce[274];
    u32 field_18ce0;
    u8 padding_18ce4[12];
    u32 field_18cf0;
    u8 padding_18cf4[72];
    s16 field_18d3c;
    u8 padding_18d3e[274];
    u32 field_18e50;
    u8 padding_18e54[12];
    u32 field_18e60;
    u8 padding_18e64[72];
    s16 field_18eac;
    u8 padding_18eae[274];
    u32 field_18fc0;
    u8 padding_18fc4[12];
    u32 field_18fd0;
    u8 padding_18fd4[72];
    s16 field_1901c;
    u8 padding_1901e[13742];
    u32 field_1c5cc;
    u8 padding_1c5d0[24];
    u32 field_1c5e8;
    u32 field_1c5ec;
    u8 padding_1c5f0[8];
    u32 field_1c5f8;
    u8 padding_1c5fc[996];
    u32 field_1c9e0;
};
struct Data_func_ov018_021f75bc_arg0_fielda9f0 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov018_021f75bc_arg0_fieldab60 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov018_021f75bc_arg0 {
    u8 padding_0[43384];
    u32 field_a978;
    u32 field_a97c;
    u8 padding_a980[112];
    struct Data_func_ov018_021f75bc_arg0_fielda9f0 * field_a9f0;
    u8 padding_a9f4[12];
    u32 field_aa00;
    u8 padding_aa04[72];
    s16 field_aa4c;
    u8 padding_aa4e[154];
    u32 field_aae8;
    u32 field_aaec;
    u8 padding_aaf0[112];
    struct Data_func_ov018_021f75bc_arg0_fieldab60 * field_ab60;
    u8 padding_ab64[12];
    u32 field_ab70;
    u8 padding_ab74[72];
    s16 field_abbc;
};
struct Data_func_ov018_021f4e44_arg0 {
    u8 padding_0[55848];
    s16 field_da28;
    u8 padding_da2a[366];
    u16 field_db98;
    u8 padding_db9a[366];
    u16 field_dd08;
    u8 padding_dd0a[59586];
    u32 field_1c5cc;
    u8 field_1c5d0;
    u8 padding_1c5d1[1];
    u8 field_1c5d2;
    u8 field_1c5d3;
    u8 padding_1c5d4[28];
    u32 field_1c5f0;
    u8 padding_1c5f4[12];
    u32 field_1c600;
    u8 padding_1c604[17480];
    u32 field_20a4c;
    u32 field_20a50;
    u32 field_20a54;
    u32 field_20a58;
    u32 field_20a5c;
    u32 field_20a60;
};
struct Data_func_ov018_021f5298_arg0_field181f8 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov018_021f5298_arg0_field18368 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov018_021f5298_arg0_field184d8 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov018_021f5298_arg0_field18648 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov018_021f5298_arg0 {
    u8 padding_0[55848];
    u16 field_da28;
    u8 padding_da2a[366];
    u16 field_db98;
    u8 padding_db9a[366];
    u16 field_dd08;
    u8 padding_dd0a[42222];
    struct Data_func_ov018_021f5298_arg0_field181f8 * field_181f8;
    u8 padding_181fc[12];
    u32 field_18208;
    u8 padding_1820c[72];
    s16 field_18254;
    u8 padding_18256[274];
    struct Data_func_ov018_021f5298_arg0_field18368 * field_18368;
    u8 padding_1836c[12];
    u32 field_18378;
    u8 padding_1837c[72];
    s16 field_183c4;
    u8 padding_183c6[66];
    u16 field_18408;
    u8 padding_1840a[206];
    struct Data_func_ov018_021f5298_arg0_field184d8 * field_184d8;
    u8 padding_184dc[12];
    u32 field_184e8;
    u8 padding_184ec[72];
    s16 field_18534;
    u8 padding_18536[274];
    struct Data_func_ov018_021f5298_arg0_field18648 * field_18648;
    u8 padding_1864c[12];
    u32 field_18658;
    u8 padding_1865c[72];
    s16 field_186a4;
    u8 padding_186a6[16166];
    u32 field_1c5cc;
    u8 field_1c5d0;
    u8 padding_1c5d1[1];
    u8 field_1c5d2;
    u8 field_1c5d3;
    u8 padding_1c5d4[28];
    u32 field_1c5f0;
    u8 padding_1c5f4[12];
    u32 field_1c600;
};
struct Data_func_ov018_021f574c_arg0 {
    u8 padding_0[55848];
    s16 field_da28;
    u8 padding_da2a[60322];
    u32 field_1c5cc;
    u8 field_1c5d0;
    u8 padding_1c5d1[1];
    u8 field_1c5d2;
    u8 field_1c5d3;
    u8 padding_1c5d4[28];
    u32 field_1c5f0;
    u8 padding_1c5f4[4];
    u32 field_1c5f8;
    u8 padding_1c5fc[4];
    u32 field_1c600;
    u8 padding_1c604[17480];
    u32 field_20a4c;
    u32 field_20a50;
    u32 field_20a54;
    u32 field_20a58;
    u32 field_20a5c;
    u32 field_20a60;
};
struct Data_func_ov018_021f706c_arg0 {
    u8 padding_0[116172];
    u32 field_1c5cc;
    u8 field_1c5d0;
    u8 padding_1c5d1[1];
    u8 field_1c5d2;
    u8 field_1c5d3;
};
struct Data_func_ov018_021f7fec_arg0_fielddc {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov018_021f7fec_arg0_field2370 {
    u8 padding_0[8];
    u16 field_8;
};
struct Data_func_ov018_021f7fec_arg0 {
    u8 padding_0[200];
    u32 * field_c8;
    u32 field_cc;
    u32 field_d0;
    u8 padding_d4[4];
    u32 field_d8;
    struct Data_func_ov018_021f7fec_arg0_fielddc * field_dc;
    u16 field_e0;
    u8 padding_e2[2];
    u16 field_e4;
    u8 padding_e6[10];
    u32 field_f0;
    u16 field_f4;
    u16 field_f6;
    u16 field_f8;
    u16 field_fa;
    u8 padding_fc[40];
    u8 field_124;
    u8 field_125;
    u8 padding_126[54];
    u32 field_15c;
    u8 padding_160[108];
    u32 * field_1cc;
    u32 field_1d0;
    u32 field_1d4;
    u8 padding_1d8[36];
    u8 field_1fc;
    u8 field_1fd;
    u8 padding_1fe[54];
    u32 field_234;
    u8 padding_238[128];
    u32 field_2b8;
    u8 padding_2bc[220];
    u32 field_398;
    u8 padding_39c[12];
    u32 field_3a8;
    u8 padding_3ac[72];
    s16 field_3f4;
    u8 padding_3f6[44];
    s16 field_422;
    u8 padding_424[556];
    u8 field_650;
    u8 padding_651[947];
    u8 field_a04;
    u8 field_a05;
    u8 padding_a06[54];
    u32 field_a3c;
    u8 padding_a40[128];
    u32 field_ac0;
    u8 padding_ac4[220];
    u32 field_ba0;
    u8 padding_ba4[12];
    u32 field_bb0;
    u8 padding_bb4[72];
    s16 field_bfc;
    u8 padding_bfe[44];
    s16 field_c2a;
    u8 padding_c2c[924];
    u8 field_fc8;
    u8 padding_fc9[947];
    u8 field_137c;
    u8 field_137d;
    u8 padding_137e[54];
    u32 field_13b4;
    u8 padding_13b8[128];
    u32 field_1438;
    u8 padding_143c[220];
    u32 field_1518;
    u8 padding_151c[12];
    u32 field_1528;
    u8 padding_152c[72];
    s16 field_1574;
    u8 padding_1576[44];
    s16 field_15a2;
    u8 padding_15a4[2028];
    u8 field_1d90;
    u8 padding_1d91[947];
    u8 field_2144;
    u8 field_2145;
    u8 padding_2146[54];
    u32 field_217c;
    u8 padding_2180[496];
    struct Data_func_ov018_021f7fec_arg0_field2370 * field_2370;
    u8 padding_2374[396];
    u32 field_2500;
    u32 field_2504;
    u8 field_2508;
    u8 padding_2509[7];
    u16 field_2510;
    u8 padding_2512[2];
    u16 field_2514;
    u16 field_2516;
    s16 field_2518;
    u8 padding_251a[2];
    u8 field_251c;
    u8 padding_251d[7];
    u32 field_2524;
    u8 padding_2528[12];
    u32 field_2534;
    u8 padding_2538[72];
    u32 field_2580;
    s32 field_2584;
    u32 field_2588;
    s32 field_258c;
    u32 field_2590;
    s32 field_2594;
    u8 padding_2598[212];
    u8 field_266c;
    u8 field_266d;
    u8 padding_266e[54];
    u32 field_26a4;
    u8 padding_26a8[224];
    u32 field_2788;
    u32 field_278c;
    u32 field_2790;
    u32 field_2794;
    u8 padding_2798[8];
    u32 field_27a0;
    u32 field_27a4;
    u32 field_27a8;
    u32 field_27ac;
    u8 padding_27b0[996];
    u8 field_2b94;
    u8 field_2b95;
    u8 padding_2b96[54];
    u32 field_2bcc;
};
struct Data_func_ov018_021f8604_arg0 {
    u8 padding_0[8];
    u32 * field_8;
};
struct Data_func_ov018_021f8678_arg0 {
    u8 padding_0[13581];
    u8 field_350d;
    u8 field_350e;
    u8 field_350f;
    u8 field_3510;
    s8 field_3511;
    u8 padding_3512[7];
    s8 field_3519;
    s8 field_351a;
    s8 field_351b;
    u8 padding_351c[56];
    u8 field_3554;
    u8 field_3555;
    u8 padding_3556[10];
    u8 * field_3560;
    void * field_3564;
    u32 field_3568;
    u32 field_356c;
    u8 padding_3570[16];
    u32 field_3580;
    u8 * field_3584;
    u8 * field_3588;
    u8 * field_358c;
};
struct Data_func_ov018_021f8ac0_arg0 {
    u8 padding_0[8];
    u32 * field_8;
    u8 padding_c[214];
    u16 field_e2;
    u8 padding_e4[4];
    u32 field_e8;
    u8 padding_ec[20];
    u32 field_100;
    u8 padding_104[248];
    u8 field_1fc;
    u8 field_1fd;
    u8 padding_1fe[2054];
    u8 field_a04;
    u8 field_a05;
    u8 padding_a06[2422];
    u8 field_137c;
    u8 field_137d;
    u8 padding_137e[3526];
    u8 field_2144;
    u8 field_2145;
    u8 padding_2146[1318];
    u8 field_266c;
    u8 field_266d;
    u8 padding_266e[1318];
    u8 field_2b94;
    u8 field_2b95;
};
struct Data_func_ov018_021f8bf0_arg0 {
    u8 padding_0[228];
    u16 field_e4;
    u8 padding_e6[1218];
    u16 field_5a8;
    u16 field_5aa;
    u8 padding_5ac[164];
    u8 field_650;
};
struct Data_func_ov018_021f8bf0_arg1 {
    u8 padding_0[20];
    s16 field_14;
    s16 field_16;
    u8 padding_18[32];
    s16 field_38;
    s16 field_3a;
    u8 padding_3c[128];
    u8 field_bc;
};
struct Data_func_ov018_021f8ce4_arg0 {
    u8 padding_0[8];
    u32 * field_8;
    u8 padding_c[13560];
    u32 field_3504;
    s32 field_3508;
};
struct Data_func_ov018_021f8f34_arg0 {
    u8 padding_0[228];
    u16 field_e4;
    u8 padding_e6[3642];
    u16 field_f20;
    u16 field_f22;
    u8 padding_f24[164];
    u8 field_fc8;
};
struct Data_func_ov018_021f8f34_arg1 {
    u8 padding_0[20];
    s16 field_14;
    s16 field_16;
    u8 padding_18[32];
    s16 field_38;
    s16 field_3a;
    u8 padding_3c[128];
    u8 field_bc;
};
struct Data_func_ov018_021f9200_arg0 {
    u8 padding_0[228];
    u16 field_e4;
    u8 padding_e6[7170];
    u16 field_1ce8;
    u16 field_1cea;
    u8 padding_1cec[164];
    u8 field_1d90;
};
struct Data_func_ov018_021f9200_arg1 {
    u8 padding_0[20];
    s16 field_14;
    s16 field_16;
    u8 padding_18[32];
    s16 field_38;
    s16 field_3a;
    u8 padding_3c[128];
    u8 field_bc;
};
struct Data_func_ov018_021f9494_arg0 {
    u8 padding_0[8];
    u32 * field_8;
    u8 padding_c[13544];
    u32 field_34f4;
    s32 field_34f8;
};
struct Data_func_ov018_021f95d0_arg0 {
    u8 padding_0[8];
    u32 * field_8;
    u8 padding_c[214];
    u16 field_e2;
    u16 field_e4;
    u8 padding_e6[2];
    u32 field_e8;
    u8 padding_ec[20];
    u32 field_100;
    u8 padding_104[248];
    u8 field_1fc;
    u8 field_1fd;
    u8 padding_1fe[1106];
    u8 field_650;
    u8 padding_651[947];
    u8 field_a04;
    u8 field_a05;
    u8 padding_a06[2422];
    u8 field_137c;
    u8 field_137d;
    u8 padding_137e[3526];
    u8 field_2144;
    u8 field_2145;
    u8 padding_2146[1318];
    u8 field_266c;
    u8 field_266d;
    u8 padding_266e[186];
    u32 field_2728;
    u8 padding_272c[220];
    u32 field_2808;
    u8 padding_280c[12];
    u32 field_2818;
    u8 padding_281c[72];
    s16 field_2864;
    u8 padding_2866[44];
    s16 field_2892;
    u8 padding_2894[768];
    u8 field_2b94;
    u8 field_2b95;
    u8 padding_2b96[1290];
    u32 field_30a0;
    u8 padding_30a4[220];
    u32 field_3180;
    u8 padding_3184[12];
    u32 field_3190;
    u8 padding_3194[72];
    s16 field_31dc;
    u8 padding_31de[44];
    s16 field_320a;
    u8 padding_320c[4];
    u32 field_3210;
    u8 padding_3214[220];
    u32 field_32f0;
    u8 padding_32f4[12];
    u32 field_3300;
    u8 padding_3304[72];
    s16 field_334c;
    u8 padding_334e[44];
    s16 field_337a;
    u8 padding_337c[4];
    u32 field_3380;
    u8 padding_3384[220];
    u32 field_3460;
    u8 padding_3464[12];
    u32 field_3470;
    u8 padding_3474[72];
    s16 field_34bc;
    u8 padding_34be[44];
    s16 field_34ea;
    u8 padding_34ec[32];
    u8 field_350c;
    u8 padding_350d[1];
    u8 field_350e;
};
struct Data_func_ov018_021f9814_arg0 {
    u8 padding_0[8];
    u32 * field_8;
    u8 padding_c[1604];
    u8 field_650;
    u8 padding_651[11931];
    u32 field_34ec;
    s32 field_34f0;
    u8 padding_34f4[24];
    u8 field_350c;
    u8 padding_350d[1];
    u8 field_350e;
};
struct Data_func_ov018_021f9904_arg0 {
    u8 padding_0[8];
    u32 * field_8;
    u8 padding_c[13536];
    u32 field_34ec;
    s32 field_34f0;
    u8 padding_34f4[8];
    u32 field_34fc;
    s32 field_3500;
};
struct Data_func_ov018_021f99a0_arg0 {
    u8 padding_0[8];
    u32 * field_8;
    u8 padding_c[214];
    u16 field_e2;
    u8 padding_e4[4];
    u32 field_e8;
    u8 padding_ec[20];
    u32 field_100;
    u8 padding_104[248];
    u8 field_1fc;
    u8 field_1fd;
    u8 padding_1fe[13038];
    u32 field_34ec;
    s32 field_34f0;
};
struct Data_func_ov018_021f99f8_arg0 {
    u8 padding_0[508];
    u8 field_1fc;
    u8 field_1fd;
    u8 padding_1fe[2054];
    u8 field_a04;
    u8 field_a05;
    u8 padding_a06[2422];
    u8 field_137c;
    u8 field_137d;
    u8 padding_137e[3526];
    u8 field_2144;
    u8 field_2145;
    u8 padding_2146[1318];
    u8 field_266c;
    u8 field_266d;
    u8 padding_266e[1318];
    u8 field_2b94;
    u8 field_2b95;
};
struct Data_func_ov018_021f9a60_arg0 {
    u8 padding_0[13582];
    u8 field_350e;
    u8 field_350f;
    u8 field_3510;
    u8 padding_3511[79];
    u8 * field_3560;
};
struct Data_func_ov018_021f9c64_arg0 {
    u8 padding_0[13581];
    u8 field_350d;
    u8 field_350e;
    u8 field_350f;
    u8 padding_3510[9];
    u8 field_3519;
    u8 padding_351a[74];
    u32 field_3564;
    u32 field_3568;
};
struct Data_func_ov018_021f9cf4_arg0 {
    u8 padding_0[13582];
    u8 field_350e;
    u8 field_350f;
    u8 padding_3510[10];
    s8 field_351a;
    s8 field_351b;
    u8 padding_351c[56];
    u8 field_3554;
    u8 field_3555;
    s8 field_3556;
    u8 padding_3557[13];
    void * field_3564;
    u8 padding_3568[24];
    u32 field_3580;
};
struct Data_func_ov018_021f9d40_arg0_field3560 {
    u8 padding_0[2];
    s8 field_2;
};
struct Data_func_ov018_021f9d40_arg0 {
    u8 padding_0[13582];
    u8 field_350e;
    u8 padding_350f[11];
    s8 field_351a;
    s8 field_351b;
    u8 padding_351c[56];
    u8 field_3554;
    u8 field_3555;
    s8 field_3556;
    u8 padding_3557[9];
    struct Data_func_ov018_021f9d40_arg0_field3560 * field_3560;
    void * field_3564;
    u8 padding_3568[24];
    u8 * field_3580;
};
struct Data_func_ov018_021f9ee0_arg0 {
    u8 padding_0[13583];
    u8 field_350f;
    u8 padding_3510[9];
    s8 field_3519;
    u8 padding_351a[78];
    u32 field_3568;
};
struct Data_func_ov018_021f9f20_arg0 {
    u8 padding_0[13593];
    s8 field_3519;
    u8 padding_351a[78];
    u32 field_3568;
};
struct Data_func_ov018_021f9fdc_arg0 {
    u8 padding_0[13583];
    u8 field_350f;
    u8 padding_3510[9];
    s8 field_3519;
    u8 padding_351a[82];
    u32 field_356c;
};
struct Data_func_ov018_021fa018_arg0 {
    u8 padding_0[13593];
    s8 field_3519;
    u8 padding_351a[82];
    u32 field_356c;
};
struct Data_func_ov018_021fa0c8_arg0 {
    u8 padding_0[13583];
    u8 field_350f;
    u8 padding_3510[1];
    s8 field_3511;
    u8 padding_3512[8];
    s8 field_351a;
    s8 field_351b;
    u8 padding_351c[104];
    u8 * field_3584;
};
struct Data_func_ov018_021fa1c0_arg0 {
    u8 padding_0[13583];
    u8 field_350f;
    u8 padding_3510[9];
    s8 field_3519;
    s8 field_351a;
    s8 field_351b;
    u8 padding_351c[108];
    u8 * field_3588;
};
struct Data_func_ov018_021fa2ac_arg0 {
    u8 padding_0[13583];
    u8 field_350f;
    u8 padding_3510[9];
    s8 field_3519;
    u8 padding_351a[114];
    u8 * field_358c;
};
struct Data_func_ov018_021fa330_arg0 {
    u8 padding_0[13583];
    u8 field_350f;
};
struct Data_func_ov018_021fa5a8_arg0_field3560 {
    u8 padding_0[2];
    s8 field_2;
};
struct Data_func_ov018_021fa5a8_arg0 {
    u8 padding_0[13582];
    u8 field_350e;
    u8 padding_350f[11];
    s8 field_351a;
    s8 field_351b;
    u8 padding_351c[56];
    u8 field_3554;
    u8 padding_3555[1];
    s8 field_3556;
    u8 padding_3557[9];
    struct Data_func_ov018_021fa5a8_arg0_field3560 * field_3560;
    u8 padding_3564[28];
    u8 * field_3580;
};
struct Data_func_ov018_021faedc_arg1 {
    u8 padding_0[13664];
    u8 * field_3560;
};
extern M2C_UNK ** DestructWidgetList_02012908(struct Data_DestructWidgetList_02012908_arg0 *);
extern M2C_UNK ** DestroySceneObject(struct Data_DestroySceneObject_arg0 *);
extern M2C_UNK ** DestructTextPanel(struct Data_DestructTextPanel_arg0 *);
extern s16 GetArrangementBarX(struct Data_func_ov018_021f44b0_arg0 *);
extern s32 NextMicrogameRandomValue(struct Data_NextMicrogameRandomValue_arg0 *);
extern s32 LoadTwoResources(s32);
extern s32 DestroySoundHandle();
extern s32 target_02005b70_a1(s32);
extern s32 DestroyMemberAt20(struct Data_DestroyMemberAt20_arg0 *);
extern s32 ConstructMenuControlBase(s32);
extern s32 AttachSpriteWidgetToVector(void *, void *, s32 *, s32, void *, s32, s32, s32);
extern s32 DestructWidget_02012898();
extern s32 target_02012898_a1(struct Data_DestructWidget_02012898_arg0 *);
extern s32 DynamicCast(s32 *, M2C_UNK *, M2C_UNK *, s32);
extern s32 IsSoundPatternInactive_021ed3c8(u8 *, s32);
extern s32 GetCurrentSoundSelectionValue(struct Data_func_ov018_021f78e4_arg0 *);
extern s32 IsArrangementMode5(struct Data_func_ov018_021f7928_arg0 *);
extern s32 IsArrangementMode1(struct Data_func_ov018_021f7940_arg0 *);
extern s32 HasActiveSoundPattern(void *);
extern s32 BuildGeneratorMelodicPhrase(struct Data_func_ov018_021fa5a8_arg0 *, u32, s32, u8);
extern struct Data_GetMessageString_result * GetMessageString(M2C_UNK *, s32);
extern struct Data_GetArrayElement16_result * GetArrayElement16(struct Data_GetArrayElement16_arg0 *, u32);
extern u64 _s32_div_f(s32, s32);
extern u64 RuntimeU32Div(u32, u32);
extern u8 target_01ffe200[];
extern u8 target_020c0544[];
extern u8 target_020c165c[];
extern u8 target_020c94f4[];
extern u8 target_021a0b5c[];
extern u8 target_021a2760[];
extern u8 target_021a2b6b[];
extern u8 target_021a2b75[];
extern u8 target_021a2bf4[];
extern u8 target_021a2bfc[];
extern u8 target_021a2c0c[];
extern u8 target_021a2c1c[];
extern u8 GetCurrentSoundSelectionByte(struct Data_func_ov018_021f78a0_arg0 *);
extern u8 target_021fef88[];
extern u8 target_021fef92[];
extern u8 target_021fef9c[];
extern u8 target_021fefb0[];
extern u8 target_021fefbc[];
extern u8 target_021fefcc[];
extern u8 target_021fefdc[];
extern u8 target_02200488[];
extern u8 target_022004a0[];
extern u8 target_022004b8[];
extern u8 target_022004d0[];
extern u8 target_0220056c[];
extern u8 target_02200570[];
extern u8 target_02200578[];
extern u8 target_02200580[];
extern u8 target_022007c4[];
extern u8 target_02200bf0[];
extern u8 target_02200d18[];
extern u8 target_0220a244[];
extern u8 target_0220ad1c[];
extern u8 target_0220aea0[];
extern u8 target_0220b0a0[];
extern u8 target_0220b29c[];
extern u8 target_0220b39c[];
extern u8 target_0220b5de[];
extern u8 target_0220c3dc[];
extern u8 target_0220c434[];
extern u8 target_0220c4e4[];
extern u8 target_0220c4f0[];
extern u8 target_0220c4fc[];
extern u8 target_0220c528[];
extern u8 target_0220c574[];
extern u8 target_0220c634[];
extern u8 target_0220c774[];
extern u8 target_0220c8f4[];
extern u8 target_0220cb34[];
extern u8 target_0220cb40[];
extern void * DestructImageBuffer(struct Data_DestructImageBuffer_arg0 *);
extern void * DestructImageBufferC(struct Data_DestructImageBufferC_arg0 *);
extern void * ConstructMenuControlBaseB(struct Data_ConstructMenuControlBaseB_arg0 *);
extern void * ConstructWidgetList_02011758();
extern void * DestructSceneControlBaseMembers(struct Data_DestructSceneControlBaseMembers_arg0 *, struct Data_DestructSceneControlBaseMembers_arg1 *);
extern void * DestructInstrumentPickerPanel(struct Data_func_ov018_021e0a34_arg0 *);
extern void OperatorDelete_02002878(void);
extern void PlaySoundEffect();
extern void ConstructSceneControlBase(struct Data_ConstructSceneControlBase_arg0 *);
extern void CopyTilemapRectangle(struct Data_CopyTilemapRectangle_arg0 *, s32, s32, u32, u32, void *, s32, s32);
extern void LoadScreenTilemap(struct Data_LoadScreenTilemap_arg0 *, M2C_UNK *, s32, s32);
extern void SetSpriteAnimationIndex(struct Data_SetSpriteAnimationIndex_arg0 *, s16);
extern void StartWidgetMotion(struct Data_StartWidgetMotion_arg0 *, u8, u8, s32, s32, s32, s32);
extern void UpdateAnimationTimer(struct Data_UpdateAnimationTimer_arg0 *);
extern void EnableButtonAndRefresh(struct Data_EnableButtonAndRefresh_arg0 *);
extern void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
extern void MoveWidgetToAbsolutePositionAlt(struct Data_MoveWidgetToAbsolutePositionAlt_arg0 *, s16, s32, u16, u8);
extern void MoveSpriteToObjectPos(struct Data_MoveSpriteToObjectPos_arg0 *, struct Data_MoveSpriteToObjectPos_arg1 *, u16, s32);
extern void AttachChildToVector_02010eb0(struct Data_AttachChildToVector_02010eb0_arg0 *, void *);
extern void SetEntryAnimation(struct Data_SetEntryAnimation_arg0 *, s32, s32);
extern void InitTempoTiming(struct Data_InitTempoTiming_arg0 *, s32);
extern void ConfigurePromptActions_02038290(struct Data_ConfigurePromptActions_02038290_arg0 *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void HideTransferPromptControls(void);
extern void SetSelectionPromptLayout(struct Data_SetSelectionPromptLayout_arg0 *, s16, s16, u16, u16, s16, s16, u16, u16, void *, s32, s32, s32, s32, s32, s32, s16);
extern void MemCopyAsm(void *, u32, u32);
extern void ConstructArrayElements(void *, s32, s32, void *, void *);
extern void DestroyArray(void *, s32, s32, void *);
extern void ReleaseSongArrangementResources(struct Data_func_ov018_021eeb3c_arg0 *);
extern void RefreshArrangementBarImages(struct Data_func_ov018_021f3560_arg0 *);
extern void UpdateTempoIndexDigits(struct Data_func_ov018_021f3698_arg0 *);
extern void UpdatePlaybackTimeDigits(struct Data_func_ov018_021f374c_arg0 *);
extern void UpdateSongLengthTimeDigits(struct Data_func_ov018_021f38f0_arg0 *);
extern void UpdateSoundPatternMarker(struct Data_func_ov018_021f39e0_arg0 *);
extern void RefreshArrangementBarControls_021f3af0(struct Data_func_ov018_021f3af0_arg0 *);
extern void RefreshArrangementStripPositions(struct Data_func_ov018_021f3c7c_arg0 *);
extern void UpdateArrangementPreviewPlayback(struct Data_func_ov018_021f3d84_arg0 *);
extern void UpdateSoundPatternHighlights(void *);
extern void SaveSongUndoSnapshotNoAnim(struct Data_func_ov018_021f4620_arg0 *);
extern void RestoreSoundEditorSnapshot(struct Data_func_ov018_021f4778_arg0 *);
extern void RefreshSoundPatternView_021f4af8(struct Data_func_ov018_021f4af8_arg0 *, s32, s32);
extern void UpdateScrollingArrangementScore(struct Data_func_ov018_021f4e44_arg0 *);
extern void target_021f5298_a1(struct Data_func_ov018_021f5298_arg0 *);
extern void UpdateScrollingScoreNotes(struct Data_func_ov018_021f574c_arg0 *);
extern void DoNothing_021f5ba0(void);
extern void SelectSoundPattern(struct Data_func_ov018_021f6550_arg0 *, u32);
extern void BuildSoundPatternBeatMasks(struct Data_func_ov018_021f6f18_arg0 *);
extern void UpdateTrackPlayMarker(struct Data_func_ov018_021f706c_arg0 *, s32, s16, s32);
extern void CopySoundPattern(void *, struct Data_func_ov018_021f719c_arg1 *);
extern void SelectSoundPanelLayout(struct Data_func_ov018_021f75bc_arg0 *, s32);
extern void LinkCastChildToSelfAndResetPos(struct Data_func_ov018_021f8604_arg0 *);
extern void ShowSoundSelectionPrompt_021f8ac0(struct Data_func_ov018_021f8ac0_arg0 *);
extern void HideSoundOptionControls(struct Data_func_ov018_021f99f8_arg0 *);
extern void GenerateChordSequence_021f9a60(struct Data_func_ov018_021f9a60_arg0 *);
extern void ChooseGeneratedRhythmPatterns(struct Data_func_ov018_021f9c64_arg0 *);
extern void GenerateArrangementBars(struct Data_func_ov018_021f9cf4_arg0 *, s32);
extern void GenerateMelodyPhraseNotes(struct Data_func_ov018_021f9d40_arg0 *, u8 *, s32);
extern void ProcessGeneratedSongTracks(struct Data_func_ov018_021f9ee0_arg0 *, s32);
extern void FillChordRootRhythmTrack(struct Data_func_ov018_021f9f20_arg0 *, s32);
extern void FillPercussionRowsForTracks(struct Data_func_ov018_021f9fdc_arg0 *, s32);
extern void FillSoundPercussionRows(struct Data_func_ov018_021fa018_arg0 *, s32);
extern void CopyPresetMelody(struct Data_func_ov018_021fa0c8_arg0 *, s32);
extern void CopyPresetBass(struct Data_func_ov018_021fa1c0_arg0 *, s32);
extern void CopyGeneratedPatternToSongRecords(struct Data_func_ov018_021fa2ac_arg0 *, s32);
extern void TransposeGeneratedNotes(struct Data_func_ov018_021fa330_arg0 *, s8 *, s32, s32, s32);
extern void ChooseWeightedChord(u8 *, struct Data_func_ov018_021faedc_arg1 *, u8, u8, u8);

void SelectSongGeneratorOptionButton3(struct Data_func_ov018_021f9200_arg0 *arg0,struct Data_func_ov018_021f9200_arg1 *arg1)

{
  if ((uint)arg0->field_1d90 == (uint)arg1->field_bc) {
    return;
  }
  SetEntryAnimation((struct Data_SetEntryAnimation_arg0 *)
                (arg0->padding_e6 + (uint)arg0->field_1d90 * 0x170 + 0x134e),0,(uint)arg0->field_e4)
  ;
  SetEntryAnimation((struct Data_SetEntryAnimation_arg0 *)
                (arg0->padding_e6 + (uint)arg1->field_bc * 0x170 + 0x134e),0,arg0->field_e4 + 1);
  arg0->field_1d90 = arg1->field_bc;
  MoveSpriteToObjectPos((struct Data_MoveSpriteToObjectPos_arg0 *)(arg0->padding_e6 + 0x1bee),
                (struct Data_MoveSpriteToObjectPos_arg1 *)arg1,8,4);
  PlaySoundEffect(((u8 *)(arg0) + 0xc0), 14);
  return;
}
