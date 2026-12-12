/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateEditorListScroll ov019_021eb30c_usa_recovered_types
#define SetEntryAnimationIfChanged target_02011994
#define ClampInt_021e93b8 target_021e93b8
#define _s32_div_f target_020b3f68
#define ApplySpriteOnce target_02005bbc
#define StopSoundHandle_02005be0 target_02005be0
#define LoadEditorPanelTiles_Surface25A0 target_021f697c
#define LoadEditorPanelTiles_Surface25C8 target_021f69e8
#define GetAbsoluteY target_0200eeec
#define RandomRangeInclusive_01ff80b4 target_01ff80b4
#define CheckFileExistsWhenIdle target_0200604c
#define CountActiveRuleEntries_0202dde8 target_0202dde8
#define CountActiveRuleEntries target_0202de40
#define CountPackedEntries target_0202de9c
#define IsObjectRuleSlotUsed target_02030a34
#define IsEditorRuleSet target_02030ad8
#define ClearObjectNameEntry target_02030f94
#define CountActiveMicrogameObjects target_020313b4
#define GetObjectAnimationByte16 target_02031458
#define IsSceneEnabled target_02039dbc
#define RuntimeU32Div target_020b4174
#define GetMessageString target_0200c3cc
#define SeekControlAnimationToEnd target_0200e360
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
#define ApplyMicrogameObjectVelocity target_01ffd0e0
#define SetMicrogameObjectPosAndUpdateOthers target_01ffd8f4
#define SubmitMicrogameObjectPosition target_01ffdcbc
#define AdvanceSequenceCounter target_02001c50
#define ApplySpriteIfEnabled target_02005b84
#define PlaySoundEffect target_02005ba4
#define PlaySoundEffectAlt target_02005bb0
#define FillTileRect_02008ec0 target_02008ec0
#define CopyTilemapRectangle target_0200906c
#define SetSpriteAnimationIndex target_0200aa2c
#define ClearFlagAndRefresh_0200d49c target_0200d49c
#define ResetAnimationIfActive target_0200e460
#define CloseControlIfOpen target_0200e4a4
#define SetWidgetPosition target_0200e560
#define SetControlVisibility target_0200ea20
#define SetAnimationActive target_0200ee2c
#define SetControlPositionAndRefresh target_0200ef44
#define UpdateEditorAnimationE8 target_02011910
#define SetEntryAnimation target_02011960
#define InitPreviewDescriptor target_02016854
#define UpdateEditorObjectAnimationRecord target_02032fd8
#define DrawEditorPromptBackground target_02038ca0
#define HideEditorPanelWithMotion target_02039864
#define NNS_SndPlayerSetVolume target_0208c368
#define SetEditorPanelInputDisabled target_021e31d0
#define SelectFirstEditorTab target_021e8274
#define ClampInt_021ea514 target_021ea514
#define ClampS16_021eb858 target_021eb858
#define DrawSpriteLabel_021f17e0 target_021f17e0
#define LoadEditorPanelTiles1180 target_021f73c0
#define LoadEditorPanelTiles1400 target_021f7418
#define UpdateRuleTypeIconSprite target_021f7470
#define DrawRuleTypeIconSprite target_021f750c
#define DrawRuleSubtypeIconSprite target_021f75ac
#define LoadEditorPanelTiles3480 target_021f7684
#define LoadEditorPanelTiles3700 target_021f76dc
#define LoadEditorPromptTilemap_021f7b18 target_021f7b18
#define StartEditorObjectMotionPreview target_021f908c
#define RefreshAnimationFrameControls target_021f9654
#define SetEditorObjectPositionClamped target_021fb9cc
#define UpdatePopupSideArrows target_021fc800
#define UpdateRegionPopupButtons target_021fc8a0
#define SnapEditorRegionToGrid target_021fd3ac
#define RefreshEditorObjectToolbar target_021fd5b0
#define LoadEditorRecordControls target_021fdb88
#define OpenEditorListPanel target_021fde10
#define LoadEditorChoiceGrid target_021fe0d0
#define LoadEditorActionChoices target_021feafc
#define OpenEditorChoiceGridPanel target_021ffe5c
#define LoadEditorFramePicker target_0220044c
#define LoadEditorOptionFields target_02200694
#define LoadEditorObjectPosition target_022008d0
#define ResetEditorDragCursor target_022011e0
#define LoadEditorRegionBounds target_02201284
#define DrawEditorRegionPreviewBox target_022018bc
#define RefreshEditorCoordinateControls target_0220197c
#define OpenEditorRuleValuePanel target_02201c10
#define LoadEditorRegionMode target_02201d1c
#define LoadEditorRecordTimeline target_02202038
#define ConfigureSelectionPrompt_02202ad0 target_02202ad0
#define OpenEditorObjectSlotPanel target_02202c3c
#define PositionEditorList target_02203818
#define PositionEditorSelectionList target_02203fc4
#define PositionEditorPanel_022041c0 target_022041c0
#define PositionEditorPanel_02204278 target_02204278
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

struct Data_SubmitMicrogameObjectPosition_arg0_field4_field0 {
    u8 padding_0[40];
    u32 field_28;
};
struct Data_SubmitMicrogameObjectPosition_arg0 {
    u8 padding_0[4];
    struct Data_SubmitMicrogameObjectPosition_arg0_field4_field0 ** field_4;
    u8 padding_8[60];
    u8 field_44;
    u8 field_45;
};
struct Data_AdvanceSequenceCounter_arg0 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
};
struct Data_ApplySpriteOnce_arg0 {
    u8 padding_0[4];
    u8 field_4;
};
struct Data_StopSoundHandle_02005be0_arg0 {
    u8 padding_0[4];
    u8 field_4;
};
struct Data_CheckFileExistsWhenIdle_arg0 {
    u8 padding_0[872496];
    u32 field_d5030;
    u8 padding_d5034[158];
    u8 field_d50d2;
};
struct Data_CopyTilemapRectangle_arg0 {
    u8 padding_0[10];
    u16 field_a;
    u16 field_c;
};
struct Data_SetSpriteAnimationIndex_arg0 {
    u8 padding_0[28];
    u32 field_1c;
    u8 padding_20[12];
    u32 field_2c;
    u8 padding_30[72];
    s16 field_78;
};
struct Data_ClearFlagAndRefresh_0200d49c_arg0 {
    u8 padding_0[8];
    u8 field_8;
};
struct Data_SeekControlAnimationToEnd_arg0 {
    u8 padding_0[60];
    s16 field_3c;
    u8 padding_3e[2];
    u8 field_40;
    u8 padding_41[7];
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
struct Data_ResetAnimationIfActive_arg0 {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_CloseControlIfOpen_arg0 {
    u8 padding_0[44];
    u8 field_2c;
    u8 padding_2d[27];
    u32 field_48;
};
struct Data_SetWidgetPosition_arg0 {
    u8 padding_0[56];
    u16 field_38;
    u16 field_3a;
};
struct Data_SetControlVisibility_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_SetAnimationActive_arg0 {
    u8 padding_0[44];
    u8 field_2c;
};
struct Data_GetAbsoluteY_arg0 {
    u8 padding_0[22];
    s16 field_16;
    u8 padding_18[34];
    s16 field_3a;
};
struct Data_SetControlPositionAndRefresh_arg0 {
    u8 padding_0[20];
    u16 field_14;
    u16 field_16;
};
struct Data_SetEntryAnimation_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[358];
    s16 field_16e;
};
struct Data_SetEntryAnimationIfChanged_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[358];
    s16 field_16e;
};
struct Data_InitPreviewDescriptor_arg0 {
    u8 padding_0[8];
    u16 field_8;
};
struct Data_UpdateEditorObjectAnimationRecord_arg0 {
    u8 padding_0[200];
    u32 field_c8;
    u8 field_cc;
    u8 padding_cd[19];
    u32 field_e0;
    u32 field_e4;
    u32 field_e8;
    u8 padding_ec[12];
    u32 field_f8;
};
struct Data_DrawEditorPromptBackground_arg0 {
    u8 padding_0[3248];
    u8 field_cb0;
};
struct Data_HideEditorPanelWithMotion_arg0 {
    u8 padding_0[3624];
    u16 field_e28;
    s16 field_e2a;
    u8 padding_e2c[34];
    u16 field_e4e;
    u8 padding_e50[120];
    u32 field_ec8;
    u32 field_ecc;
};
struct Data_func_ov019_021e31d0_arg0 {
    u8 padding_0[10768];
    u8 field_2a10;
    u8 padding_2a11[11255];
    u8 field_5608;
    u8 padding_5609[6319];
    u8 field_6eb8;
    u8 padding_6eb9[3375];
    u8 field_7be8;
    u8 padding_7be9[11823];
    u8 field_aa18;
    u8 padding_aa19[29319];
    u8 field_11ca0;
    u8 padding_11ca1[11103];
    u8 field_14800;
    u8 padding_14801[3159];
    u8 field_15458;
    u8 padding_15459[4999];
    u8 field_167e0;
    u8 padding_167e1[4263];
    u8 field_17888;
    u8 padding_17889[2055];
    u8 field_18090;
    u8 padding_18091[13479];
    u8 field_1b538;
    u8 padding_1b539[14543];
    u8 field_1ee08;
    u8 padding_1ee09[1879];
    u8 field_1f560;
    u8 padding_1f561[8287];
    u8 field_215c0;
};
struct Data_func_ov019_021e8274_arg0 {
    u8 padding_0[177988];
    u32 field_2b744;
};
struct Data_func_ov019_021e9ab0_arg0 {
    u8 padding_0[178024];
    u32 field_2b768;
};
struct Data_func_ov019_021e9d6c_arg0 {
    u8 padding_0[177968];
    s32 field_2b730;
    u8 padding_2b734[52];
    u32 field_2b768;
    u8 padding_2b76c[136];
    u32 field_2b7f4;
    u8 padding_2b7f8[70];
    u8 field_2b83e;
};
struct Data_func_ov019_021e9d6c_arg1 {
    u8 padding_0[20];
    s16 field_14;
    s16 field_16;
    u8 padding_18[32];
    s16 field_38;
    s16 field_3a;
};
struct Data_func_ov019_021ea030_arg0_fieldf370 {
    u8 padding_0[12];
    u32 field_c;
};
struct Data_func_ov019_021ea030_arg0 {
    u8 padding_0[62320];
    struct Data_func_ov019_021ea030_arg0_fieldf370 * field_f370;
    u8 padding_f374[8];
    s32 field_f37c;
    u8 padding_f380[76];
    u32 field_f3cc;
    u32 field_f3d0;
    u8 padding_f3d4[732];
    u32 field_f6b0;
    u8 padding_f6b4[264];
    u8 field_f7bc;
};
struct Data_func_ov019_021ea0a4_arg0_fieldf370 {
    u8 padding_0[12];
    u32 field_c;
};
struct Data_func_ov019_021ea0a4_arg0 {
    u8 padding_0[62320];
    struct Data_func_ov019_021ea0a4_arg0_fieldf370 * field_f370;
    u8 padding_f374[8];
    s32 field_f37c;
    u8 padding_f380[76];
    u32 field_f3cc;
    u32 field_f3d0;
    u8 padding_f3d4[732];
    u32 field_f6b0;
    u8 padding_f6b4[264];
    u8 field_f7bc;
    u8 padding_f7bd[11];
    u32 field_f7c8;
    u8 padding_f7cc[114532];
    u32 field_2b730;
    u8 padding_2b734[184];
    u32 field_2b7ec;
    u8 padding_2b7f0[44];
    u32 field_2b81c;
};
struct Data_func_ov019_021ea204_arg0 {
    u8 padding_0[62924];
    s16 field_f5cc;
    u8 padding_f5ce[34];
    s16 field_f5f0;
    u8 padding_f5f2[115006];
    s32 field_2b730;
    u8 padding_2b734[52];
    u32 field_2b768;
    u8 padding_2b76c[128];
    u32 field_2b7ec;
    u8 padding_2b7f0[4];
    u32 field_2b7f4;
    u8 padding_2b7f8[36];
    s32 field_2b81c;
    u32 field_2b820;
    u8 padding_2b824[28];
    s32 field_2b840;
    s32 field_2b844;
};
struct Data_func_ov019_021ea530_arg0_fieldf370 {
    u8 padding_0[12];
    u32 field_c;
};
struct Data_func_ov019_021ea530_arg0 {
    u8 padding_0[62320];
    struct Data_func_ov019_021ea530_arg0_fieldf370 * field_f370;
    u8 padding_f374[8];
    s32 field_f37c;
    u8 padding_f380[76];
    u32 field_f3cc;
    u32 field_f3d0;
    u8 padding_f3d4[1000];
    u8 field_f7bc;
    u8 padding_f7bd[114819];
    s32 field_2b840;
    s32 field_2b844;
};
struct Data_func_ov019_021ea67c_arg0_fieldf370 {
    u8 padding_0[12];
    u32 field_c;
};
struct Data_func_ov019_021ea67c_arg0 {
    u8 padding_0[62320];
    struct Data_func_ov019_021ea67c_arg0_fieldf370 * field_f370;
    u8 padding_f374[8];
    s32 field_f37c;
    u8 padding_f380[76];
    u32 field_f3cc;
    u32 field_f3d0;
    u8 padding_f3d4[115820];
    s32 field_2b840;
    s32 field_2b844;
};
struct Data_func_ov019_021ea7a4_arg0_fieldf7e8 {
    u8 padding_0[12];
    u32 field_c;
};
struct Data_func_ov019_021ea7a4_arg0 {
    u8 padding_0[63464];
    struct Data_func_ov019_021ea7a4_arg0_fieldf7e8 * field_f7e8;
    u8 padding_f7ec[8];
    s32 field_f7f4;
    u8 padding_f7f8[76];
    u32 field_f844;
    u32 field_f848;
    u8 padding_f84c[114404];
    u32 field_2b730;
    u8 padding_2b734[220];
    u32 field_2b810;
};
struct Data_func_ov019_021ea85c_arg0_fieldf7e8 {
    u8 padding_0[12];
    u32 field_c;
};
struct Data_func_ov019_021ea85c_arg0 {
    u8 padding_0[63464];
    struct Data_func_ov019_021ea85c_arg0_fieldf7e8 * field_f7e8;
    u8 padding_f7ec[8];
    s32 field_f7f4;
    u8 padding_f7f8[76];
    u32 field_f844;
    u32 field_f848;
    u8 padding_f84c[114404];
    u32 field_2b730;
    u8 padding_2b734[220];
    u32 field_2b810;
};
struct Data_func_ov019_021ea970_arg0_fieldf7e8 {
    u8 padding_0[12];
    u32 field_c;
};
struct Data_func_ov019_021ea970_arg0 {
    u8 padding_0[63464];
    struct Data_func_ov019_021ea970_arg0_fieldf7e8 * field_f7e8;
    u8 padding_f7ec[8];
    s32 field_f7f4;
    u8 padding_f7f8[76];
    u32 field_f844;
    u32 field_f848;
    u8 padding_f84c[1096];
    u32 field_fc94;
    u8 padding_fc98[377];
    u8 field_fe11;
};
struct Data_func_ov019_021ea9f0_arg0 {
    u8 padding_0[63476];
    s32 field_f7f4;
    u8 padding_f7f8[76];
    u32 field_f844;
    u32 field_f848;
};
struct Data_func_ov019_021eaa8c_arg0_fieldf7e8 {
    u8 padding_0[12];
    u32 field_c;
};
struct Data_func_ov019_021eaa8c_arg0 {
    u8 padding_0[63464];
    struct Data_func_ov019_021eaa8c_arg0_fieldf7e8 * field_f7e8;
    u8 padding_f7ec[8];
    s32 field_f7f4;
    u8 padding_f7f8[76];
    u32 field_f844;
    u32 field_f848;
    u8 padding_f84c[1477];
    u8 field_fe11;
    u8 padding_fe12[112926];
    u32 field_2b730;
    u8 padding_2b734[52];
    u32 field_2b768;
    u8 padding_2b76c[124];
    u32 field_2b7e8;
};
struct Data_func_ov019_021eac24_arg0 {
    u8 padding_0[67152];
    u8 field_10650;
    u8 padding_10651[2407];
    u32 field_10fb8;
    u8 padding_10fbc[108460];
    u32 field_2b768;
    u8 padding_2b76c[172];
    u32 field_2b818;
};
struct Data_func_ov019_021eac24_arg1 {
    u8 padding_0[12];
    s32 field_c;
    u8 padding_10[16];
    u8 field_20;
};
struct Data_func_ov019_021eae04_arg0 {
    u8 padding_0[69620];
    s32 field_10ff4;
};
struct Data_func_ov019_021eae04_arg1 {
    u8 padding_0[12];
    s32 field_c;
};
struct Data_func_ov019_021eb30c_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[71633];
    u16 field_1182a;
    u8 padding_1182c[1140];
    u8 field_11ca0;
    u8 padding_11ca1[6320];
    u8 field_13551;
    u8 padding_13552[2207];
    u8 field_13df1;
    u8 padding_13df2[5760];
    u16 field_15472;
    u8 padding_15474[91108];
    u32 field_2b858;
    u32 field_2b85c;
    u32 field_2b860;
    u32 field_2b864;
    u32 field_2b868;
    u8 padding_2b86c[4];
    u32 field_2b870;
    u32 field_2b874;
};
struct Data_func_ov019_021eb30c_arg1 {
    u8 padding_0[32];
    u8 field_20;
};
struct Data_func_ov019_021eb648_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[3159];
    u8 field_cb0;
    u8 padding_cb1[124823];
    u8 field_1f448;
    u8 padding_1f449[50143];
    s32 field_2b828;
    u8 padding_2b82c[2];
    s16 field_2b82e;
    s16 field_2b830;
    u8 padding_2b832[34];
    u8 field_2b854;
};
struct Data_func_ov019_021eb648_arg1 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_func_ov019_021eb874_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[3159];
    u8 field_cb0;
    u8 padding_cb1[7475];
    u8 field_29e4;
    u8 padding_29e5[167243];
    u32 field_2b730;
    u8 padding_2b734[52];
    u32 field_2b768;
    u8 padding_2b76c[136];
    u32 field_2b7f4;
    u8 padding_2b7f8[48];
    s32 field_2b828;
    u8 field_2b82c;
    u8 padding_2b82d[1];
    s16 field_2b82e;
    s16 field_2b830;
    s16 field_2b832;
    s16 field_2b834;
    u8 padding_2b836[8];
    u8 field_2b83e;
    u8 padding_2b83f[21];
    u8 field_2b854;
};
struct Data_func_ov019_021eb874_arg1 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_func_ov019_021ebe20_arg0 {
    u8 padding_0[68];
    u32 field_44;
    u8 padding_48[177952];
    u32 field_2b768;
};
struct Data_func_ov019_021ecc10_arg0 {
    u8 padding_0[62412];
    u32 field_f3cc;
    u32 field_f3d0;
    u8 padding_f3d4[1136];
    u32 field_f844;
    u32 field_f848;
    u8 padding_f84c[6136];
    u32 field_11044;
    u32 field_11048;
    u8 padding_1104c[108260];
    u32 field_2b730;
};
struct Data_func_ov019_021ecc10_arg1 {
    u8 padding_0[92];
    u32 field_5c;
    u32 field_60;
    u8 padding_64[80];
    u32 field_b4;
    u32 field_b8;
};
struct Data_func_ov019_021edf18_arg0 {
    u8 padding_0[62412];
    u32 field_f3cc;
    u32 field_f3d0;
    u8 padding_f3d4[1136];
    u32 field_f844;
    u32 field_f848;
    u8 padding_f84c[6136];
    u32 field_11044;
    u32 field_11048;
    u8 padding_1104c[108260];
    u32 field_2b730;
};
struct Data_func_ov019_021edf18_arg1 {
    u8 padding_0[92];
    u32 field_5c;
    u32 field_60;
    u8 padding_64[80];
    u32 field_b4;
    u32 field_b8;
};
struct Data_func_ov019_021efb48_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[177879];
    u32 field_2b730;
    u8 padding_2b734[52];
    u32 field_2b768;
    u32 field_2b76c;
};
struct Data_func_ov019_021efb48_arg1 {
    u8 padding_0[92];
    u32 field_5c;
    u32 field_60;
    u8 padding_64[80];
    u32 field_b4;
    u32 field_b8;
};
struct Data_func_ov019_021f17e0_arg2 {
    u8 padding_0[364];
    s16 field_16c;
};
struct Data_func_ov019_021f697c_arg0 {
    u8 padding_0[9636];
    u32 field_25a4;
    u32 field_25a8;
};
struct Data_func_ov019_021f69e8_arg0 {
    u8 padding_0[9676];
    u32 field_25cc;
    u32 field_25d0;
};
struct Data_func_ov019_021f73c0_arg0 {
    u8 padding_0[61628];
    u8 field_f0bc;
};
struct Data_func_ov019_021f7418_arg0 {
    u8 padding_0[61628];
    u8 field_f0bc;
};
struct Data_func_ov019_021f7470_arg0 {
    u8 padding_0[61260];
    u8 field_ef4c;
    u8 padding_ef4d[116891];
    u32 field_2b7e8;
};
struct Data_func_ov019_021f750c_arg0 {
    u8 padding_0[61260];
    u8 field_ef4c;
    u8 padding_ef4d[116895];
    u32 field_2b7ec;
};
struct Data_func_ov019_021f75ac_arg0 {
    u8 padding_0[60892];
    u8 field_eddc;
    u8 padding_eddd[117263];
    u32 field_2b7ec;
};
struct Data_func_ov019_021f7684_arg0 {
    u8 padding_0[61628];
    u8 field_f0bc;
};
struct Data_func_ov019_021f76dc_arg0 {
    u8 padding_0[61260];
    u8 field_ef4c;
};
struct Data_func_ov019_021f908c_arg0 {
    u8 padding_0[177968];
    u32 field_2b730;
    u8 padding_2b734[52];
    u32 field_2b768;
    u8 padding_2b76c[128];
    u32 field_2b7ec;
    u8 padding_2b7f0[4];
    u32 field_2b7f4;
    u8 padding_2b7f8[52];
    u8 field_2b82c;
    u8 padding_2b82d[1];
    s16 field_2b82e;
    s16 field_2b830;
    s16 field_2b832;
    s16 field_2b834;
};
struct Data_func_ov019_021f9654_arg0 {
    u8 padding_0[69568];
    u32 field_10fc0;
    u32 field_10fc4;
    u8 padding_10fc8[108448];
    u32 field_2b768;
    u8 padding_2b76c[140];
    u32 field_2b7f8;
    u32 field_2b7fc;
    u8 padding_2b800[24];
    u32 field_2b818;
};
struct Data_func_ov019_021f9724_arg0_field10fe8 {
    u8 padding_0[12];
    u32 field_c;
};
struct Data_func_ov019_021f9724_arg0 {
    u8 padding_0[69608];
    struct Data_func_ov019_021f9724_arg0_field10fe8 * field_10fe8;
    u8 padding_10fec[8];
    u32 field_10ff4;
    u8 padding_10ff8[76];
    u32 field_11044;
    u32 field_11048;
    u8 padding_1104c[108260];
    u32 field_2b730;
    u8 padding_2b734[40];
    u32 field_2b75c;
    u8 padding_2b760[172];
    u32 field_2b80c;
    u32 field_2b810;
};
struct Data_func_ov019_021fb9cc_arg0 {
    u8 padding_0[10724];
    u8 field_29e4;
    u8 padding_29e5[117539];
    u32 field_1f508;
    u8 padding_1f50c[49700];
    s32 field_2b730;
    u8 padding_2b734[52];
    u32 field_2b768;
    u8 padding_2b76c[136];
    u32 field_2b7f4;
    u8 padding_2b7f8[54];
    s16 field_2b82e;
    s16 field_2b830;
};
struct Data_func_ov019_021fc8a0_arg0 {
    u8 padding_0[3248];
    u8 field_cb0;
    u8 padding_cb1[174971];
    u8 field_2b82c;
    u8 padding_2b82d[3];
    s16 field_2b830;
    u8 padding_2b832[2];
    s16 field_2b834;
};
struct Data_func_ov019_021fd3ac_arg0 {
    u8 padding_0[178222];
    s16 field_2b82e;
    s16 field_2b830;
    s16 field_2b832;
    s16 field_2b834;
};
struct Data_func_ov019_021fd5b0_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[177879];
    u32 field_2b730;
    u8 padding_2b734[16];
    u32 field_2b744;
    u8 padding_2b748[204];
    u32 field_2b814;
};
struct Data_func_ov019_021fdb88_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[177935];
    u32 field_2b768;
    u32 field_2b76c;
    u8 padding_2b770[132];
    u32 field_2b7f4;
    u32 field_2b7f8;
    u32 field_2b7fc;
    u16 field_2b800;
    u16 field_2b802;
    u8 padding_2b804[4];
    u32 field_2b808;
    u8 padding_2b80c[8];
    u32 field_2b814;
    u8 padding_2b818[56];
    u32 field_2b850;
};
struct Data_func_ov019_021fde10_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[177879];
    u32 field_2b730;
    u8 padding_2b734[212];
    u32 field_2b808;
    u8 padding_2b80c[68];
    u32 field_2b850;
    u8 padding_2b854[4];
    u32 field_2b858;
    u32 field_2b85c;
};
struct Data_func_ov019_021fe0d0_arg0 {
    u8 padding_0[93448];
    u8 field_16d08;
    u8 padding_16d09[735];
    u8 field_16fe8;
    u8 padding_16fe9[83783];
    s32 field_2b730;
    u8 padding_2b734[180];
    u32 field_2b7e8;
    u32 field_2b7ec;
    u8 field_2b7f0;
    u8 padding_2b7f1[1];
    u8 field_2b7f2;
    u8 padding_2b7f3[25];
    u32 field_2b80c;
    u8 padding_2b810[30];
    u16 field_2b82e;
    u16 field_2b830;
};
struct Data_func_ov019_021feafc_arg0 {
    u8 padding_0[96608];
    u8 field_17960;
    u8 padding_17961[367];
    u8 field_17ad0;
    u8 padding_17ad1[80991];
    s32 field_2b730;
    u8 padding_2b734[52];
    u32 field_2b768;
    u8 padding_2b76c[124];
    u32 field_2b7e8;
    u32 field_2b7ec;
    u8 field_2b7f0;
    u8 padding_2b7f1[1];
    u8 field_2b7f2;
    u8 padding_2b7f3[29];
    s32 field_2b810;
    u8 padding_2b814[26];
    u16 field_2b82e;
    u16 field_2b830;
};
struct Data_func_ov019_021ffe5c_arg0 {
    u8 padding_0[177968];
    s32 field_2b730;
    u8 padding_2b734[52];
    u32 field_2b768;
    u8 padding_2b76c[124];
    u32 field_2b7e8;
    u32 field_2b7ec;
    u8 field_2b7f0;
    u8 field_2b7f1;
    u8 field_2b7f2;
    u8 padding_2b7f3[33];
    u32 field_2b814;
};
struct Data_func_ov019_0220044c_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[60371];
    u8 field_ec2c;
    u8 padding_ec2d[117507];
    u32 field_2b730;
    u8 padding_2b734[52];
    u32 field_2b768;
    u8 padding_2b76c[124];
    u32 field_2b7e8;
    u32 field_2b7ec;
    u8 field_2b7f0;
    u8 padding_2b7f1[1];
    u8 field_2b7f2;
    u8 padding_2b7f3[5];
    u32 field_2b7f8;
    u32 field_2b7fc;
    u8 padding_2b800[20];
    u32 field_2b814;
    s32 field_2b818;
    u8 padding_2b81c[18];
    u16 field_2b82e;
    u16 field_2b830;
};
struct Data_func_ov019_02200694_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[60371];
    u8 field_ec2c;
    u8 padding_ec2d[117563];
    u32 field_2b768;
    u8 padding_2b76c[128];
    u32 field_2b7ec;
    u8 field_2b7f0;
    u8 padding_2b7f1[1];
    u8 field_2b7f2;
    u8 padding_2b7f3[1];
    u32 field_2b7f4;
    u32 field_2b7f8;
    u32 field_2b7fc;
    u8 padding_2b800[20];
    u32 field_2b814;
    u32 field_2b818;
    u8 padding_2b81c[18];
    u16 field_2b82e;
    u16 field_2b830;
};
struct Data_func_ov019_022008d0_arg0 {
    u8 padding_0[14308];
    u8 field_37e4;
    u8 padding_37e5[367];
    u8 field_3954;
    u8 padding_3955[367];
    u8 field_3ac4;
    u8 padding_3ac5[367];
    u8 field_3c34;
    u8 padding_3c35[111275];
    u8 field_1eee0;
    u8 padding_1eee1[1103];
    u8 field_1f330;
    u8 padding_1f331[83];
    u32 field_1f384;
    u32 field_1f388;
    u8 padding_1f38c[188];
    u8 field_1f448;
    u8 padding_1f449[179];
    u16 field_1f4fc;
    u8 padding_1f4fe[10];
    u32 field_1f508;
    u8 padding_1f50c[49700];
    s32 field_2b730;
    u8 padding_2b734[52];
    u32 field_2b768;
    u32 field_2b76c;
    u8 padding_2b770[124];
    u32 field_2b7ec;
    u8 field_2b7f0;
    u8 padding_2b7f1[1];
    u8 field_2b7f2;
    u8 padding_2b7f3[1];
    u32 field_2b7f4;
    u8 padding_2b7f8[16];
    u32 field_2b808;
    u8 padding_2b80c[28];
    u32 field_2b828;
    u8 padding_2b82c[2];
    s16 field_2b82e;
    s16 field_2b830;
    u8 padding_2b832[366];
    u32 field_2b9a0;
};
struct Data_func_ov019_022011e0_arg0 {
    u8 padding_0[12100];
    u8 field_2f44;
    u8 padding_2f45[2207];
    u8 field_37e4;
    u8 padding_37e5[367];
    u8 field_3954;
    u8 padding_3955[367];
    u8 field_3ac4;
    u8 padding_3ac5[367];
    u8 field_3c34;
    u8 padding_3c35[367];
    u8 field_3da4;
    u8 padding_3da5[367];
    u8 field_3f14;
};
struct Data_func_ov019_02201284_arg0 {
    u8 padding_0[128568];
    u8 field_1f638;
    u8 padding_1f639[49399];
    s32 field_2b730;
    u8 padding_2b734[52];
    u32 field_2b768;
    u32 field_2b76c;
    u8 padding_2b770[120];
    u32 field_2b7e8;
    u32 field_2b7ec;
    u8 field_2b7f0;
    u8 padding_2b7f1[1];
    u8 field_2b7f2;
    u8 padding_2b7f3[21];
    u32 field_2b808;
    u8 padding_2b80c[28];
    u32 field_2b828;
    u8 field_2b82c;
    u8 padding_2b82d[1];
    u16 field_2b82e;
    u16 field_2b830;
    u16 field_2b832;
    u16 field_2b834;
    u8 padding_2b836[8];
    u8 field_2b83e;
    u8 padding_2b83f[353];
    u32 field_2b9a0;
};
struct Data_func_ov019_022018bc_arg0 {
    u8 padding_0[68];
    s32 field_44;
    u8 padding_48[178148];
    u8 field_2b82c;
    u8 padding_2b82d[1];
    s16 field_2b82e;
    s16 field_2b830;
    s16 field_2b832;
    s16 field_2b834;
    u8 padding_2b836[206];
    u32 field_2b904;
    u32 field_2b908;
    u8 padding_2b90c[4];
    u32 field_2b910;
    u32 field_2b914;
    u32 field_2b918;
    u32 field_2b91c;
};
struct Data_func_ov019_0220197c_arg0 {
    u8 padding_0[117512];
    u8 field_1cb08;
    u8 padding_1cb09[4111];
    u8 field_1db18;
    u8 padding_1db19[367];
    u8 field_1dc88;
    u8 padding_1dc89[56031];
    u32 field_2b768;
    u32 field_2b76c;
    u8 padding_2b770[120];
    u32 field_2b7e8;
    u8 padding_2b7ec[4];
    u8 field_2b7f0;
    u8 padding_2b7f1[1];
    u8 field_2b7f2;
    u8 padding_2b7f3[21];
    u32 field_2b808;
    u8 padding_2b80c[34];
    s16 field_2b82e;
    u8 padding_2b830[2];
    s16 field_2b832;
};
struct Data_func_ov019_02201c10_arg0 {
    u8 padding_0[178024];
    u32 field_2b768;
    u8 padding_2b76c[128];
    u32 field_2b7ec;
    u8 field_2b7f0;
    u8 padding_2b7f1[1];
    u8 field_2b7f2;
    u8 padding_2b7f3[41];
    u32 field_2b81c;
};
struct Data_func_ov019_02201d1c_arg0 {
    u8 padding_0[177968];
    u32 field_2b730;
    u8 padding_2b734[52];
    u32 field_2b768;
    u8 padding_2b76c[128];
    u32 field_2b7ec;
    u8 field_2b7f0;
    u8 padding_2b7f1[1];
    u8 field_2b7f2;
    u8 padding_2b7f3[45];
    u32 field_2b820;
    u8 padding_2b824[8];
    u8 field_2b82c;
    u8 padding_2b82d[1];
    u16 field_2b82e;
    u16 field_2b830;
    u16 field_2b832;
    u16 field_2b834;
    u8 padding_2b836[8];
    u8 field_2b83e;
};
struct Data_func_ov019_02202038_arg0 {
    u8 padding_0[12100];
    u8 field_2f44;
    u8 padding_2f45[1103];
    u8 field_3394;
    u8 padding_3395[735];
    u8 field_3674;
    u8 padding_3675[367];
    u8 field_37e4;
    u8 padding_37e5[367];
    u8 field_3954;
    u8 padding_3955[367];
    u8 field_3ac4;
    u8 padding_3ac5[367];
    u8 field_3c34;
    u8 padding_3c35[1081];
    s16 field_406e;
    u8 padding_4070[20];
    u8 field_4084;
    u8 padding_4085[345];
    s16 field_41de;
    u8 padding_41e0[20];
    u8 field_41f4;
    u8 padding_41f5[345];
    s16 field_434e;
    u8 padding_4350[20];
    u8 field_4364;
    u8 padding_4365[367];
    u8 field_44d4;
    u8 padding_44d5[118677];
    u16 field_2146a;
    u8 padding_2146c[41668];
    s32 field_2b730;
    u8 padding_2b734[52];
    u32 field_2b768;
    u32 field_2b76c;
    u8 padding_2b770[120];
    s32 field_2b7e8;
    s32 field_2b7ec;
    u8 field_2b7f0;
    u8 field_2b7f1;
    u8 padding_2b7f2[14];
    s16 field_2b800;
    s16 field_2b802;
    s16 field_2b804;
    s16 field_2b806;
    u32 field_2b808;
    u8 padding_2b80c[34];
    u16 field_2b82e;
    u16 field_2b830;
    u16 field_2b832;
    u16 field_2b834;
    u8 padding_2b836[34];
    u32 field_2b858;
    u32 field_2b85c;
    u32 field_2b860;
};
struct Data_func_ov019_02202ad0_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[12011];
    u8 field_2f44;
    u8 padding_2f45[4415];
    u8 field_4084;
    u8 padding_4085[367];
    u8 field_41f4;
    u8 padding_41f5[367];
    u8 field_4364;
    u8 padding_4365[367];
    u8 field_44d4;
};
struct Data_func_ov019_02202c3c_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[177939];
    u32 field_2b76c;
    u8 padding_2b770[152];
    u32 field_2b808;
    u8 padding_2b80c[68];
    u32 field_2b850;
};
struct Data_func_ov019_02203818_arg0 {
    u8 padding_0[60508];
    u32 field_ec5c;
    u32 field_ec60;
    u8 padding_ec64[11206];
    u16 field_1182a;
    u8 padding_1182c[400];
    u32 field_119bc;
    u8 padding_119c0[580];
    u32 field_11c04;
    u8 padding_11c08[105256];
    u32 field_2b730;
    u8 padding_2b734[52];
    u32 field_2b768;
    u32 field_2b76c;
    u8 padding_2b770[120];
    u32 field_2b7e8;
    u32 field_2b7ec;
    u8 padding_2b7f0[3];
    u8 field_2b7f3;
    u8 padding_2b7f4[108];
    u32 field_2b860;
};
struct Data_func_ov019_02203fc4_arg0 {
    u8 padding_0[60508];
    u32 field_ec5c;
    u32 field_ec60;
    u8 padding_ec64[11206];
    u16 field_1182a;
    u8 padding_1182c[106244];
    u32 field_2b730;
    u8 padding_2b734[56];
    u32 field_2b76c;
    u8 padding_2b770[120];
    u32 field_2b7e8;
    u8 padding_2b7ec[116];
    u32 field_2b860;
};
struct Data_func_ov019_022041c0_arg0 {
    u8 padding_0[60460];
    u8 field_ec2c;
    u8 padding_ec2d[135];
    u32 field_ecb4;
    u32 field_ecb8;
};
struct Data_func_ov019_02204278_arg0 {
    u8 padding_0[60460];
    u8 field_ec2c;
    u8 padding_ec2d[135];
    u32 field_ecb4;
    u32 field_ecb8;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_020ba9c0;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_020c975c;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_022089dc;
extern M2C_UNK target_0220b5e0;
extern s32 target_01ffe200;
extern s32 target_021a2760;
extern s32 target_021cb850;
extern struct Data_CheckFileExistsWhenIdle_arg0 target_020ca010;
extern struct Data_CopyTilemapRectangle_arg0 target_021a0b20;
extern struct Data_CopyTilemapRectangle_arg0 target_021a0b5c;
extern u64 target_020b4174_pair();
s16 GetAbsoluteY(struct Data_GetAbsoluteY_arg0 *);
s32 RandomRangeInclusive_01ff80b4(M2C_UNK *, s32, s32);
s32 CheckFileExistsWhenIdle(struct Data_CheckFileExistsWhenIdle_arg0 *, s32);
s32 CountActiveRuleEntries_0202dde8(s32);
s32 CountActiveRuleEntries(s32);
s32 CountPackedEntries(s32);
s32 IsObjectRuleSlotUsed(void *, s32, s32);
s32 IsEditorRuleSet(s32, s32);
s32 ClearObjectNameEntry(s32, s32);
s32 CountActiveMicrogameObjects(s32);
s32 GetObjectAnimationByte16(s32, s32, s32);
s32 IsSceneEnabled(void);
s32 _s32_div_f(s32, s32);
s32 RuntimeU32Div(s32, s32);
s8 * GetMessageString(M2C_UNK *, s32);
u32 SeekControlAnimationToEnd(struct Data_SeekControlAnimationToEnd_arg0 *);
u32 ReadRuleBits(s32, s32, s32);
u32 ClampUnsigned_021e389c(u32, u32, u32);
void target_01ffc2e4(u8 *, s32);
void ApplyMicrogameObjectVelocity(u8 *, s32);
void SetMicrogameObjectPosAndUpdateOthers(void **, s32, s32, s32);
void SubmitMicrogameObjectPosition(struct Data_SubmitMicrogameObjectPosition_arg0 *, s32, s32, s32);
void AdvanceSequenceCounter(struct Data_AdvanceSequenceCounter_arg0 *, s32);
void ApplySpriteIfEnabled(void *, s32);
void PlaySoundEffect(void *, s32);
void PlaySoundEffectAlt(void *, s32);
void ApplySpriteOnce(struct Data_ApplySpriteOnce_arg0 *, s32);
void StopSoundHandle_02005be0(struct Data_StopSoundHandle_02005be0_arg0 *, s32);
void FillTileRect_02008ec0(void *, s32, s32, u32, u32, s32);
void CopyTilemapRectangle(struct Data_CopyTilemapRectangle_arg0 *, s32, s32, u32, u32, void *, s32, s32);
void SetSpriteAnimationIndex(struct Data_SetSpriteAnimationIndex_arg0 *, s16);
void ClearFlagAndRefresh_0200d49c(struct Data_ClearFlagAndRefresh_0200d49c_arg0 *);
void ResetAnimationIfActive(struct Data_ResetAnimationIfActive_arg0 *);
void CloseControlIfOpen(struct Data_CloseControlIfOpen_arg0 *);
void SetWidgetPosition(struct Data_SetWidgetPosition_arg0 *, s16, s16);
void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
void SetAnimationActive(struct Data_SetAnimationActive_arg0 *, s32);
void SetControlPositionAndRefresh(struct Data_SetControlPositionAndRefresh_arg0 *, s16, s16);
void UpdateEditorAnimationE8(void *);
void SetEntryAnimation(struct Data_SetEntryAnimation_arg0 *, s32, s32);
void SetEntryAnimationIfChanged(struct Data_SetEntryAnimationIfChanged_arg0 *, s32, s32);
void InitPreviewDescriptor(struct Data_InitPreviewDescriptor_arg0 *, void *, s32, s16);
void UpdateEditorObjectAnimationRecord(struct Data_UpdateEditorObjectAnimationRecord_arg0 *, s32, s32);
void DrawEditorPromptBackground(struct Data_DrawEditorPromptBackground_arg0 *, void *, s32);
void HideEditorPanelWithMotion(struct Data_HideEditorPanelWithMotion_arg0 *);
void NNS_SndPlayerSetVolume(u32 *, s8);
void SetEditorPanelInputDisabled(struct Data_func_ov019_021e31d0_arg0 *, s32);
void SelectFirstEditorTab(struct Data_func_ov019_021e8274_arg0 *, void *);
void ClampInt_021e93b8(s32 *, s32, s32);
void ClampInt_021ea514(s32 *, s32, s32);
void ClampS16_021eb858(s16 *, s32, s16);
void DrawSpriteLabel_021f17e0(void *, s8, struct Data_func_ov019_021f17e0_arg2 *, M2C_UNK *, s32);
void LoadEditorPanelTiles_Surface25A0(struct Data_func_ov019_021f697c_arg0 *, s32, s32, s32, s32);
void LoadEditorPanelTiles_Surface25C8(struct Data_func_ov019_021f69e8_arg0 *, s32, s32, s32, s32);
void LoadEditorPanelTiles1180(struct Data_func_ov019_021f73c0_arg0 *);
void LoadEditorPanelTiles1400(struct Data_func_ov019_021f7418_arg0 *);
void UpdateRuleTypeIconSprite(struct Data_func_ov019_021f7470_arg0 *);
void DrawRuleTypeIconSprite(struct Data_func_ov019_021f750c_arg0 *);
void DrawRuleSubtypeIconSprite(struct Data_func_ov019_021f75ac_arg0 *);
void LoadEditorPanelTiles3480(struct Data_func_ov019_021f7684_arg0 *);
void LoadEditorPanelTiles3700(struct Data_func_ov019_021f76dc_arg0 *);
void LoadEditorPromptTilemap_021f7b18(void *, s32);
void StartEditorObjectMotionPreview(struct Data_func_ov019_021f908c_arg0 *);
void RefreshAnimationFrameControls(struct Data_func_ov019_021f9654_arg0 *);
void target_021f9724(struct Data_func_ov019_021f9724_arg0 *);
void SetEditorObjectPositionClamped(struct Data_func_ov019_021fb9cc_arg0 *, s16, s16, s32);
void UpdatePopupSideArrows(void *);
void UpdateRegionPopupButtons(struct Data_func_ov019_021fc8a0_arg0 *);
void SnapEditorRegionToGrid(struct Data_func_ov019_021fd3ac_arg0 *);
void RefreshEditorObjectToolbar(struct Data_func_ov019_021fd5b0_arg0 *, s32, s32, s32);
void LoadEditorRecordControls(struct Data_func_ov019_021fdb88_arg0 *, s32);
void OpenEditorListPanel(struct Data_func_ov019_021fde10_arg0 *, s32);
void LoadEditorChoiceGrid(struct Data_func_ov019_021fe0d0_arg0 *, s32);
void LoadEditorActionChoices(struct Data_func_ov019_021feafc_arg0 *, s32);
void OpenEditorChoiceGridPanel(struct Data_func_ov019_021ffe5c_arg0 *, s32);
void LoadEditorFramePicker(struct Data_func_ov019_0220044c_arg0 *, s32);
void LoadEditorOptionFields(struct Data_func_ov019_02200694_arg0 *, s32);
void LoadEditorObjectPosition(struct Data_func_ov019_022008d0_arg0 *, s32);
void ResetEditorDragCursor(struct Data_func_ov019_022011e0_arg0 *, s32);
void LoadEditorRegionBounds(struct Data_func_ov019_02201284_arg0 *, s32);
void DrawEditorRegionPreviewBox(struct Data_func_ov019_022018bc_arg0 *);
void RefreshEditorCoordinateControls(struct Data_func_ov019_0220197c_arg0 *, s32);
void OpenEditorRuleValuePanel(struct Data_func_ov019_02201c10_arg0 *, s32);
void LoadEditorRegionMode(struct Data_func_ov019_02201d1c_arg0 *, s32);
void LoadEditorRecordTimeline(struct Data_func_ov019_02202038_arg0 *, s32);
void ConfigureSelectionPrompt_02202ad0(struct Data_func_ov019_02202ad0_arg0 *);
void OpenEditorObjectSlotPanel(struct Data_func_ov019_02202c3c_arg0 *, s32);
void PositionEditorList(struct Data_func_ov019_02203818_arg0 *);
void PositionEditorSelectionList(struct Data_func_ov019_02203fc4_arg0 *);
void PositionEditorPanel_022041c0(struct Data_func_ov019_022041c0_arg0 *);
void PositionEditorPanel_02204278(struct Data_func_ov019_02204278_arg0 *, s32, s32);

void UpdateEditorListScroll(struct Data_func_ov019_021eb30c_arg0 *arg0, struct Data_func_ov019_021eb30c_arg1 *arg1) {
    s32 outgoing_0;
    s32 sp4;
    s32 temp_r4;
    s32 var_r2;
    s32 var_r3;
    s32 var_r5;
    u32 temp_r0_2;
    u32 temp_r1;
    u32 temp_r1_2;
    u32 temp_r1_4;
    u32 temp_r2;
    u8 *temp_r0;
    void *temp_r1_3;

    if ((((u32) (arg0->field_11ca0 << 0x18) >> 0x1F) == 0) && (((u32) (arg0->field_58 << 0x18) >> 0x1F) == 0) && (((u32) (arg1->field_20 << 0x1C) >> 0x1F) != 0)) {
        temp_r4 = arg0->field_2b860 - (arg0->field_2b864 + arg0->field_2b868);
        if (temp_r4 > 0) {
            if ((((u32) (arg0->field_13df1 << 0x19) >> 0x1F) == 0) && (((u32) (arg0->field_13551 << 0x19) >> 0x1F) == 0)) {
                if (M2C_FIELD(&target_020c975c, u8 *, 0x78) != 0) {
                    var_r2 = M2C_FIELD(&target_020c975c, s32 *, 0);
                } else {
                    var_r2 = 0;
                }
                if (M2C_FIELD(&target_020c975c, u8 *, 0x78) != 0) {
                    var_r3 = M2C_FIELD(&target_020c975c, s32 *, 8);
                } else {
                    var_r3 = 0;
                }
                if ((var_r3 & 0x40) || (var_r3 & 0x400)) {
                    arg0->field_2b85c -= 1;
                }
                if ((var_r3 & 0x80) || (var_r3 & 2)) {
                    arg0->field_2b85c += 1;
                }
                temp_r0 = &arg0->padding_59[0x4D7];
                if (var_r2 & 0x4C2) {
                    SetEntryAnimationIfChanged((struct Data_SetEntryAnimationIfChanged_arg0 *) (&arg0->padding_59[0x4D7] + 0x13000), 0, 1);
                    SetEntryAnimationIfChanged((struct Data_SetEntryAnimationIfChanged_arg0 *) (&arg0->padding_59[0xD77] + 0x13000), 0, 1);
                } else {
                    SetEntryAnimationIfChanged((struct Data_SetEntryAnimationIfChanged_arg0 *) (&arg0->padding_59[0x4D7] + 0x13000), 0, 0);
                    SetEntryAnimationIfChanged((struct Data_SetEntryAnimationIfChanged_arg0 *) (&arg0->padding_59[0xD77] + 0x13000), 0, 0);
                }
            }
            ClampInt_021e93b8((s32 *) (&arg0->padding_59[3] + 0x2B800), 0, arg0->field_2b860 - (arg0->field_2b864 + arg0->field_2b868));
            if (arg0->field_2b858 == arg0->field_2b85c) {
                temp_r1 = arg0->field_2b874 - 1;
                arg0->field_2b874 = temp_r1;
                if (temp_r1 == 0) {
                    SetEntryAnimationIfChanged(((void *)arg0) + 0x14500, 0, 0);
                }
                StopSoundHandle_02005be0((struct Data_StopSoundHandle_02005be0_arg0 *) (&arg0->padding_59[0x987] + 0x2000), 0);
            }
            temp_r2 = arg0->field_2b85c;
            temp_r1_2 = arg0->field_2b858;
            if (temp_r1_2 != temp_r2) {
                sp4 = temp_r2 - temp_r1_2;
                ClampInt_021e93b8(&sp4, -1, 1);
                var_r5 = 0;
                arg0->field_2b858 += sp4;
                do {
                    s32 value = (s16) _s32_div_f(arg0->field_2b858 * arg0->field_2b870, temp_r4);
temp_r1_3 = (var_r5 * 0x170) + (s32) ((void *)arg0) + 0x12800;
M2C_FIELD(temp_r1_3, s16 *, 0x56) = value;
var_r5 += 1;
                } while (var_r5 <= 0xF);
                ClampInt_021e93b8((s32 *) (&arg0->padding_59[3] + 0x2B800), 0, arg0->field_2b860 - (arg0->field_2b864 + arg0->field_2b868));
                arg0->field_15472 = (0 - arg0->field_2b858) * 8;
                M2C_FIELD(arg0, s16 *, 0x215DA) = (s16) ((0 - arg0->field_2b858) * 8);
                arg0->field_1182a = (0 - arg0->field_2b858) * 8;
                M2C_FIELD(arg0, s16 *, 0x11A72) = (s16) ((0 - arg0->field_2b858) * 8);
                temp_r0_2 = arg0->field_2b864;
                if (temp_r0_2 != 0) {
                    outgoing_0 = temp_r0_2;
                    LoadEditorPanelTiles_Surface25C8((struct Data_func_ov019_021f69e8_arg0 *) arg0, 0x27, 1, (s32) arg0->field_2b858, outgoing_0);
                }
                temp_r1_4 = arg0->field_2b868;
                if (temp_r1_4 != 0) {
                    outgoing_0 = temp_r1_4;
                    LoadEditorPanelTiles_Surface25A0((struct Data_func_ov019_021f697c_arg0 *) arg0, 0x17, 1, arg0->field_2b858 + arg0->field_2b864, outgoing_0);
                }
                SetEntryAnimationIfChanged(((void *)arg0) + 0x14500, 0, 1);
                arg0->field_2b874 = 0x10;
                ApplySpriteOnce((struct Data_ApplySpriteOnce_arg0 *) (&arg0->padding_59[0x987] + 0x2000), 0xD3);
            }
        }
    }
}
