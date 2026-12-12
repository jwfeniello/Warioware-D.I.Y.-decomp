/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HideEditorHintAfterTimeout ov019_021ea9f0_usa_point_update
#define CopyTilemapRectangle target_0200906c
#define SetControlVisibility target_0200ea20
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
#define _s32_div_f target_020b3f68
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
#define ApplySpriteOnce target_02005bbc
#define StopSoundHandle_02005be0 target_02005be0
#define FillTileRect_02008ec0 target_02008ec0
#define SetSpriteAnimationIndex target_0200aa2c
#define ClearFlagAndRefresh_0200d49c target_0200d49c
#define ResetAnimationIfActive target_0200e460
#define CloseControlIfOpen target_0200e4a4
#define SetWidgetPosition target_0200e560
#define SetAnimationActive target_0200ee2c
#define SetControlPositionAndRefresh target_0200ef44
#define UpdateEditorAnimationE8 target_02011910
#define SetEntryAnimation target_02011960
#define SetEntryAnimationIfChanged target_02011994
#define InitPreviewDescriptor target_02016854
#define UpdateEditorObjectAnimationRecord target_02032fd8
#define DrawEditorPromptBackground target_02038ca0
#define HideEditorPanelWithMotion target_02039864
#define NNS_SndPlayerSetVolume target_0208c368
#define SetEditorPanelInputDisabled target_021e31d0
#define SelectFirstEditorTab target_021e8274
#define ClampInt_021e93b8 target_021e93b8
#define ClampInt_021ea514 target_021ea514
#define ClampS16_021eb858 target_021eb858
#define DrawSpriteLabel_021f17e0 target_021f17e0
#define LoadEditorPanelTiles_Surface25A0 target_021f697c
#define LoadEditorPanelTiles_Surface25C8 target_021f69e8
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

struct Data_SubmitMicrogameObjectPosition_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[60];
    u8 field_44;
    u8 field_45;
};
struct Data_AdvanceSequenceCounter_arg0 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
};
struct Data_ApplySpriteOnce_arg0 {
    u8 padding_0[4];
    u8 field_4;
};
struct Data_StopSoundHandle_02005be0_arg0 {
    u8 padding_0[4];
    u8 field_4;
};
struct Data_CopyTilemapRectangle_arg0 {
    u8 padding_0[10];
    u16 field_a;
    u16 field_c;
};
struct Data_SetSpriteAnimationIndex_arg0 {
    u8 padding_0[120];
    s16 field_78;
};
struct Data_ClearFlagAndRefresh_0200d49c_arg0 {
    u8 padding_0[8];
    u8 field_8;
};
struct Data_SeekControlAnimationToEnd_arg0 {
    u8 padding_0[72];
    u32 field_48;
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
    u8 padding_cc[20];
    u32 field_e0;
    u8 padding_e4[4];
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
};
struct Data_func_ov019_021e9d6c_arg1 {
    u8 padding_0[20];
    s16 field_14;
    s16 field_16;
    u8 padding_18[32];
    s16 field_38;
    s16 field_3a;
};
struct Data_func_ov019_021ea030_arg0 {
    u8 padding_0[62332];
    u32 field_f37c;
    u8 padding_f380[816];
    u32 field_f6b0;
};
struct Data_func_ov019_021ea0a4_arg0 {
    u8 padding_0[62332];
    u32 field_f37c;
    u8 padding_f380[816];
    u32 field_f6b0;
};
struct Data_func_ov019_021ea530_arg0 {
    u8 padding_0[62332];
    u32 field_f37c;
};
struct Data_func_ov019_021ea67c_arg0 {
    u8 padding_0[62332];
    u32 field_f37c;
};
struct Data_func_ov019_021ea7a4_arg0 {
    u8 padding_0[63476];
    u32 field_f7f4;
};
struct Data_func_ov019_021ea85c_arg0 {
    u8 padding_0[63476];
    u32 field_f7f4;
};
struct Data_func_ov019_021ea970_arg0 {
    u8 padding_0[63476];
    u32 field_f7f4;
};
struct Data_func_ov019_021ea9f0_arg0 {
    u8 padding_0[63476];
    u32 field_f7f4;
};
struct Data_func_ov019_021eaa8c_arg0 {
    u8 padding_0[63476];
    u32 field_f7f4;
};
struct Data_func_ov019_021eac24_arg1 {
    u8 padding_0[32];
    u8 field_20;
};
struct Data_func_ov019_021eae04_arg0 {
    u8 padding_0[69620];
    u32 field_10ff4;
};
struct Data_func_ov019_021eae04_arg1 {
    u8 padding_0[12];
    u32 field_c;
};
struct Data_func_ov019_021eb30c_arg0 {
    u8 padding_0[72864];
    u8 field_11ca0;
};
struct Data_func_ov019_021eb874_arg1 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_func_ov019_021efb48_arg0 {
    u8 padding_0[88];
    u8 field_58;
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
};
struct Data_func_ov019_021f750c_arg0 {
    u8 padding_0[61260];
    u8 field_ef4c;
};
struct Data_func_ov019_021f7684_arg0 {
    u8 padding_0[61628];
    u8 field_f0bc;
};
struct Data_func_ov019_021f76dc_arg0 {
    u8 padding_0[61260];
    u8 field_ef4c;
};
struct Data_func_ov019_021f9654_arg0 {
    u8 padding_0[69568];
    u32 field_10fc0;
    u32 field_10fc4;
};
struct Data_func_ov019_021fc8a0_arg0 {
    u8 padding_0[3248];
    u8 field_cb0;
};
struct Data_func_ov019_021fd5b0_arg0 {
    u8 padding_0[88];
    u8 field_58;
};
struct Data_func_ov019_021fdb88_arg0 {
    u8 padding_0[88];
    u8 field_58;
};
struct Data_func_ov019_021fde10_arg0 {
    u8 padding_0[88];
    u8 field_58;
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
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_022089dc;
extern M2C_UNK target_0220b5e0;
extern s32 target_01ffe200;
extern s32 target_021a2760;
extern s32 target_021cb850;
extern struct Data_CopyTilemapRectangle_arg0 target_021a0b20;
extern struct Data_CopyTilemapRectangle_arg0 target_021a0b5c;
extern u64 target_020b4174_pair();
s16 GetAbsoluteY(struct Data_GetAbsoluteY_arg0 *);
s32 RandomRangeInclusive_01ff80b4(M2C_UNK *, s32, s32);
s32 CheckFileExistsWhenIdle(void *, s32);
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
void SelectFirstEditorTab(void *, void *);
void ClampInt_021e93b8(u32 *, s32, s32);
void ClampInt_021ea514(u32 *, s32, s32);
void ClampS16_021eb858(s16 *, s32, s16);
void DrawSpriteLabel_021f17e0(void *, s8, struct Data_func_ov019_021f17e0_arg2 *, M2C_UNK *, s32);
void LoadEditorPanelTiles_Surface25A0(struct Data_func_ov019_021f697c_arg0 *, s32, s32, s32, s32);
void LoadEditorPanelTiles_Surface25C8(struct Data_func_ov019_021f69e8_arg0 *, s32, s32, s32, s32);
void LoadEditorPanelTiles1180(struct Data_func_ov019_021f73c0_arg0 *);
void LoadEditorPanelTiles1400(struct Data_func_ov019_021f7418_arg0 *);
void UpdateRuleTypeIconSprite(struct Data_func_ov019_021f7470_arg0 *);
void DrawRuleTypeIconSprite(struct Data_func_ov019_021f750c_arg0 *);
void DrawRuleSubtypeIconSprite(void *);
void LoadEditorPanelTiles3480(struct Data_func_ov019_021f7684_arg0 *);
void LoadEditorPanelTiles3700(struct Data_func_ov019_021f76dc_arg0 *);
void LoadEditorPromptTilemap_021f7b18(void *, s32);
void StartEditorObjectMotionPreview(void *);
void RefreshAnimationFrameControls(struct Data_func_ov019_021f9654_arg0 *);
void target_021f9724(void *);
void SetEditorObjectPositionClamped(void *, s16, s16, s32);
void UpdatePopupSideArrows(void *);
void UpdateRegionPopupButtons(struct Data_func_ov019_021fc8a0_arg0 *);
void SnapEditorRegionToGrid(void *);
void RefreshEditorObjectToolbar(struct Data_func_ov019_021fd5b0_arg0 *, s32, s32, s32);
void LoadEditorRecordControls(struct Data_func_ov019_021fdb88_arg0 *, s32);
void OpenEditorListPanel(struct Data_func_ov019_021fde10_arg0 *, s32);
void LoadEditorChoiceGrid(void *, s32);
void LoadEditorActionChoices(void *, s32);
void OpenEditorChoiceGridPanel(void *, s32);
void LoadEditorFramePicker(void *, s32);
void LoadEditorOptionFields(void *, s32);
void LoadEditorObjectPosition(void *, s32);
void ResetEditorDragCursor(struct Data_func_ov019_022011e0_arg0 *, s32);
void LoadEditorRegionBounds(void *, s32);
void DrawEditorRegionPreviewBox(void *);
void RefreshEditorCoordinateControls(void *, s32);
void OpenEditorRuleValuePanel(void *, s32);
void LoadEditorRegionMode(void *, s32);
void LoadEditorRecordTimeline(void *, s32);
void ConfigureSelectionPrompt_02202ad0(struct Data_func_ov019_02202ad0_arg0 *);
void OpenEditorObjectSlotPanel(struct Data_func_ov019_02202c3c_arg0 *, s32);
void PositionEditorList(void *);
void PositionEditorSelectionList(void *);
void PositionEditorPanel_022041c0(struct Data_func_ov019_022041c0_arg0 *);
void PositionEditorPanel_02204278(struct Data_func_ov019_02204278_arg0 *, s32, s32);

void HideEditorHintAfterTimeout(struct Data_func_ov019_021ea9f0_arg0 *arg0) {
    M2C_UNK outgoing_14;
    M2C_UNK outgoing_10;
    s32 outgoing_c;
    s32 outgoing_8;
    void *outgoing_4;
    u32 outgoing_0;
    s32 temp_r1;

    if ((s32) arg0->field_f7f4 >= 0x78000) {
        outgoing_0 = 0x10;
        outgoing_4 = &arg0->padding_0[0x124] + 0x2800;
        outgoing_8 = 0;
        outgoing_c = 0;
        CopyTilemapRectangle(&target_021a0b20, 4, 7, 0x18U, outgoing_0, outgoing_4, outgoing_8, outgoing_c);
        SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_0[0x3E8] + 0xF400), 0);
        arg0->field_f7f4 = 0;
        {
            struct Point { s32 x, y; } point;
            point.x = VOL_FIELD(&target_0220b5e0, s32 *, 0x118);
            point.y = VOL_FIELD(&target_0220b5e0, s32 *, 0x11C) - 0x70;
            *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0xF844)) = point;
        }
    }
}
