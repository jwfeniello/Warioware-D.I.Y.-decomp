/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BeginOrMoveEditorRectSelection ov019_021f0574_usa_embedded_dispatch
#define GetTouchOffsetX target_0200e268
#define GetTouchOffsetY target_0200e290
#define ApplySpriteOnce target_02005bbc
#define ResetEditorDragCursor target_022011e0
#define SetControlVisibility target_0200ea20
#define CloseEditorPopupWithSound target_02201864
#define GetTouchYRelative_021f0b50 target_021f0b50
#define CountPackedEntries target_0202de9c
#define IsObjectSlotUsed target_02030964
#define ClearObjectNameEntry target_02030f94
#define CountActiveMicrogameObjects target_020313b4
#define DrawRuleParameterText target_021f668c
#define IsEditorModeAvailable target_02206698
#define GetTouchHistoryEntry target_02005950
#define FreeTextStringBuffer target_0200c05c
#define InitCanvasSurface target_01ff82f0
#define FillBufferRange target_01ff8398
#define CopyClampedBufferRange target_01ff8488
#define SetMicrogameObjectPosAndUpdateOthers target_01ffd8f4
#define SubmitMicrogameObjectPosition target_01ffdcbc
#define PlaySoundEffect target_02005ba4
#define StopSoundHandle_02005be0 target_02005be0
#define InitTextStringBuffer target_0200c034
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define WriteRuleBits target_0202d610
#define SetRect_0203734c target_0203734c
#define DrawSpriteText_020376c4 target_020376c4
#define ResetEditorIdleTimer target_02039d3c
#define DrawTextDefaultFont target_0208b098
#define SwapHalfwords_021f0844 target_021f0844
#define StartEditorObjectMotionPreview target_021f908c
#define SnapEditorRegionToGrid target_021fd3ac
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
struct Data_SetMicrogameObjectPosAndUpdateOthers_arg0_field4_field0 {
    u8 padding_0[40];
    u32 field_28;
};
struct Data_SetMicrogameObjectPosAndUpdateOthers_arg0 {
    u8 padding_0[4];
    struct Data_SetMicrogameObjectPosAndUpdateOthers_arg0_field4_field0 ** field_4;
    u8 padding_8[60];
    u8 field_44;
    u8 field_45;
};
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
struct Data_GetTouchHistoryEntry_result {
    s16 field_0;
    s16 field_2;
    u16 field_4;
    u16 field_6;
};
struct Data_GetTouchHistoryEntry_arg0 {
    u32 field_0;
    u8 padding_4[2064];
    u32 field_814;
    u8 padding_818[4];
    u32 field_81c;
    u32 field_820;
};
struct Data_ApplySpriteOnce_arg0 {
    u8 padding_0[4];
    u8 field_4;
};
struct Data_StopSoundHandle_02005be0_arg0 {
    u32 field_0;
    u8 field_4;
};
struct Data_InitTextStringBuffer_arg0 {
    u32 field_0;
    u32 field_4;
};
struct Data_FreeTextStringBuffer_arg0 {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_GetTouchOffsetX_arg0 {
    u8 padding_0[16];
    s16 field_10;
};
struct Data_GetTouchOffsetY_arg0 {
    u8 padding_0[18];
    s16 field_12;
};
struct Data_SetControlVisibility_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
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
struct Data_SetRect_0203734c_arg0 {
    u32 field_0;
    u8 padding_4[8];
    u32 field_c;
};
struct Data_DrawSpriteText_020376c4_arg0 {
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
struct Data_ResetEditorIdleTimer_arg0 {
    u8 padding_0[9408];
    u32 field_24c0;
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
struct Data_func_ov019_021f03ec_arg1 {
    u8 padding_0[116];
    u32 field_74;
    u32 field_78;
};
struct Data_func_ov019_021f03ec_arg0 {
    u8 padding_0[3248];
    u8 field_cb0;
    u8 padding_cb1[7475];
    u8 field_29e4;
    u8 padding_29e5[1375];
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
    u8 padding_3f15[111923];
    u8 field_1f448;
};
struct Data_func_ov019_021f0494_arg1 {
    u8 padding_0[30];
    u8 field_1e;
    u8 padding_1f[2];
    u8 field_21;
    u8 padding_22[50];
    s16 field_54;
    s16 field_56;
};
struct Data_func_ov019_021f0494_arg0 {
    u8 padding_0[9408];
    u32 field_24c0;
    u8 padding_24c4[168810];
    s16 field_2b82e;
    s16 field_2b830;
};
struct Data_func_ov019_021f0574_arg0_field37b8 {
    u8 padding_0[44];
    u32 field_2c;
};
struct Data_func_ov019_021f0574_arg0_field3928 {
    u8 padding_0[44];
    u32 field_2c;
};
struct Data_func_ov019_021f0574_arg0 {
    u8 padding_0[3248];
    u8 field_cb0;
    u8 padding_cb1[7475];
    u8 field_29e4;
    u8 padding_29e5[1375];
    u8 field_2f44;
    u8 padding_2f45[2163];
    struct Data_func_ov019_021f0574_arg0_field37b8 * field_37b8;
    u8 padding_37bc[40];
    u8 field_37e4;
    u8 padding_37e5[323];
    struct Data_func_ov019_021f0574_arg0_field3928 * field_3928;
    u8 padding_392c[40];
    u8 field_3954;
    u8 padding_3955[367];
    u8 field_3ac4;
    u8 padding_3ac5[367];
    u8 field_3c34;
    u8 padding_3c35[367];
    u8 field_3da4;
    u8 padding_3da5[367];
    u8 field_3f14;
    u8 padding_3f15[161819];
    u32 field_2b730;
    u8 padding_2b734[52];
    u32 field_2b768;
    u8 padding_2b76c[192];
    u8 field_2b82c;
    u8 padding_2b82d[1];
    s16 field_2b82e;
    s16 field_2b830;
    s16 field_2b832;
    s16 field_2b834;
    u16 field_2b836;
    u16 field_2b838;
    u16 field_2b83a;
    u16 field_2b83c;
    u8 field_2b83e;
};
struct Data_func_ov019_021f0574_arg1 {
    u8 padding_0[16];
    s16 field_10;
    s16 field_12;
    u8 padding_14[13];
    u8 field_21;
};
struct Data_func_ov019_021f0770_arg1 {
    u8 padding_0[33];
    u8 field_21;
};
struct Data_func_ov019_021f0770_arg0_field2b9a0_field0 {
    u8 padding_0[40];
    u32 field_28;
};
struct Data_func_ov019_021f0770_arg0 {
    u8 padding_0[10720];
    u32 field_29e0;
    u8 field_29e4;
    u8 padding_29e5[167243];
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
    u8 padding_2b836[8];
    u8 field_2b83e;
    u8 padding_2b83f[349];
    u32 field_2b99c;
    struct Data_func_ov019_021f0770_arg0_field2b9a0_field0 ** field_2b9a0;
    u8 padding_2b9a4[60];
    u8 field_2b9e0;
    u8 field_2b9e1;
};
struct Data_func_ov019_021f0858_arg1 {
    u8 padding_0[16];
    s16 field_10;
    s16 field_12;
    u8 padding_14[10];
    u8 field_1e;
    u8 padding_1f[2];
    u8 field_21;
    u8 padding_22[50];
    s16 field_54;
    s16 field_56;
};
struct Data_func_ov019_021f0858_arg0_field2b9a0_field0 {
    u8 padding_0[40];
    u32 field_28;
};
struct Data_func_ov019_021f0858_arg0 {
    u8 padding_0[9408];
    u32 field_24c0;
    u8 padding_24c4[168556];
    u32 field_2b730;
    u8 padding_2b734[52];
    u32 field_2b768;
    u8 padding_2b76c[136];
    u32 field_2b7f4;
    u8 padding_2b7f8[54];
    s16 field_2b82e;
    s16 field_2b830;
    s16 field_2b832;
    s16 field_2b834;
    s16 field_2b836;
    s16 field_2b838;
    s16 field_2b83a;
    s16 field_2b83c;
    u8 padding_2b83e[354];
    struct Data_func_ov019_021f0858_arg0_field2b9a0_field0 ** field_2b9a0;
    u8 padding_2b9a4[60];
    u8 field_2b9e0;
    u8 field_2b9e1;
};
struct Data_func_ov019_021f0b50_arg0 {
    u8 padding_0[18];
    s16 field_12;
};
struct Data_func_ov019_021f1108_arg1 {
    u8 padding_0[33];
    u8 field_21;
    u8 padding_22[154];
    u8 field_bc;
};
struct Data_func_ov019_021f1108_arg0 {
    u8 padding_0[142796];
    s16 field_22dcc;
    s16 field_22dce;
    u8 padding_22dd0[32];
    s16 field_22df0;
    s16 field_22df2;
    u8 padding_22df4[12];
    u32 field_22e00;
    u8 padding_22e04[35172];
    u32 field_2b768;
};
struct Data_func_ov019_021f16f0_arg0 {
    u8 padding_0[29096];
    u16 field_71a8;
    u8 padding_71aa[22];
    u32 field_71c0;
    u32 field_71c4;
    u8 padding_71c8[48];
    u32 field_71f8;
    u8 padding_71fc[72];
    u16 field_7244;
    u8 padding_7246[6];
    s16 field_724c;
    u8 padding_724e[148762];
    u32 field_2b768;
};
struct Data_func_ov019_021f1740_arg0 {
    u8 padding_0[57392];
    u16 field_e030;
    u8 padding_e032[22];
    u32 field_e048;
    u32 field_e04c;
    u8 padding_e050[48];
    u32 field_e080;
    u8 padding_e084[72];
    u16 field_e0cc;
    u8 padding_e0ce[6];
    s16 field_e0d4;
    u8 padding_e0d6[120638];
    u32 field_2b814;
};
struct Data_func_ov019_021f33e4_arg0 {
    u8 padding_0[9476];
    u32 field_2504;
    u8 padding_2508[116];
    u32 field_257c;
    u32 field_2580;
    u32 field_2584;
    u32 field_2588;
    u16 field_258c;
    u8 padding_258e[2];
    u32 field_2590;
    u32 field_2594;
    u32 field_2598;
    u32 field_259c;
    u8 padding_25a0[62090];
    u16 field_1182a;
    u8 padding_1182c[176];
    u16 field_118dc;
    u16 field_118de;
    u8 padding_118e0[8];
    u8 field_118e8;
    u8 field_118e9;
    u8 padding_118ea[210];
    u32 field_119bc;
    u8 padding_119c0[368];
    u8 field_11b30;
    u8 field_11b31;
    u8 padding_11b32[210];
    u32 field_11c04;
    u8 padding_11c08[105256];
    u32 field_2b730;
    u8 padding_2b734[292];
    u32 field_2b858;
    u32 field_2b85c;
    s32 field_2b860;
    u32 field_2b864;
    u32 field_2b868;
};
struct Data_func_ov019_021f668c_arg0 {
    u8 padding_0[71884];
    u32 field_118cc;
    u8 padding_118d0[12];
    u16 field_118dc;
    u16 field_118de;
    u8 padding_118e0[8];
    u8 field_118e8;
    u8 field_118e9;
    u8 padding_118ea[210];
    u32 field_119bc;
    u8 padding_119c0[118];
    s16 field_11a36;
    u8 padding_11a38[220];
    u32 field_11b14;
    u8 padding_11b18[24];
    u8 field_11b30;
    u8 field_11b31;
    u8 padding_11b32[210];
    u32 field_11c04;
    u8 padding_11c08[118];
    s16 field_11c7e;
};
struct Data_func_ov019_021f668c_arg3_field4_field0 {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_func_ov019_021f668c_arg3 {
    u8 padding_0[4];
    struct Data_func_ov019_021f668c_arg3_field4_field0 ** field_4;
};
struct Data_func_ov019_021f908c_arg0_field2b9a0_field0 {
    u8 padding_0[40];
    u32 field_28;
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
    u8 padding_2b836[358];
    u32 field_2b99c;
    struct Data_func_ov019_021f908c_arg0_field2b9a0_field0 ** field_2b9a0;
    u8 padding_2b9a4[60];
    u8 field_2b9e0;
    u8 field_2b9e1;
    u8 padding_2b9e2[161622];
    u32 field_53138;
    u32 field_5313c;
    u8 padding_53140[4];
    u32 field_53144;
    u32 field_53148;
    u32 field_5314c;
    u32 * field_53150;
    u32 field_53154;
    u32 field_53158;
};
struct Data_func_ov019_021fd3ac_arg0 {
    u8 padding_0[178222];
    s16 field_2b82e;
    s16 field_2b830;
    s16 field_2b832;
    s16 field_2b834;
};
struct Data_func_ov019_022011e0_arg0_field2b978 {
    u8 padding_0[12];
    u32 field_c;
    u32 field_10;
};
struct Data_func_ov019_022011e0_arg0 {
    u8 padding_0[3240];
    s32 field_ca8;
    u8 padding_cac[4];
    u8 field_cb0;
    u8 padding_cb1[23];
    void * field_cc8;
    u32 field_ccc;
    u8 padding_cd0[12];
    u32 field_cdc;
    u8 padding_ce0[80];
    u32 field_d30;
    s32 field_d34;
    u32 field_d38;
    s32 field_d3c;
    u8 padding_d40[7244];
    u32 field_298c;
    u16 field_2990;
    u8 padding_2992[1458];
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
    u8 padding_3f15[162403];
    struct Data_func_ov019_022011e0_arg0_field2b978 * field_2b978;
    u32 field_2b97c;
    u16 field_2b980;
};
struct Data_func_ov019_02201864_arg0 {
    u8 padding_0[3248];
    u8 field_cb0;
    u8 padding_cb1[11059];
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
    u8 padding_3f15[161819];
    u32 field_2b730;
    u8 padding_2b734[52];
    u32 field_2b768;
    u8 padding_2b76c[192];
    u8 field_2b82c;
    u8 padding_2b82d[3];
    s16 field_2b830;
    u8 padding_2b832[2];
    s16 field_2b834;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_020c975c;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_0220b5e0;
extern s32 target_021a0a50;
extern s32 target_021cb850;
extern struct Data_GetTouchHistoryEntry_arg0 target_020c97d8;
extern "C" s16 GetTouchOffsetX(struct Data_GetTouchOffsetX_arg0 *);
extern "C" s16 GetTouchOffsetY(struct Data_GetTouchOffsetY_arg0 *);
extern "C" s16 GetTouchYRelative_021f0b50(struct Data_func_ov019_021f0b50_arg0 *);
extern "C" s32 CountPackedEntries(s32);
extern "C" s32 IsObjectSlotUsed(s32, s32);
extern "C" s32 ClearObjectNameEntry(s32, s32);
extern "C" s32 CountActiveMicrogameObjects(s32);
extern "C" s32 DrawRuleParameterText(struct Data_func_ov019_021f668c_arg0 *, s32, u8 *, struct Data_func_ov019_021f668c_arg3 *, s32, s32, u8, M2C_UNK *, M2C_UNK *);
extern "C" s32 IsEditorModeAvailable(void *);
extern "C" struct Data_GetTouchHistoryEntry_result * GetTouchHistoryEntry(struct Data_GetTouchHistoryEntry_arg0 *, s32);
extern "C" void * FreeTextStringBuffer(struct Data_FreeTextStringBuffer_arg0 *);
extern "C" void InitCanvasSurface(struct Data_InitCanvasSurface_arg0 *, s32, u32);
extern "C" void FillBufferRange(struct Data_FillBufferRange_arg0 *, s32);
extern "C" void CopyClampedBufferRange(struct Data_CopyClampedBufferRange_arg0 *, s32, s32, s32, s32);
extern "C" void SetMicrogameObjectPosAndUpdateOthers(struct Data_SetMicrogameObjectPosAndUpdateOthers_arg0 *, s32, s32, s32);
extern "C" void SubmitMicrogameObjectPosition(struct Data_SubmitMicrogameObjectPosition_arg0 *, s32, s32, s32);
extern "C" void PlaySoundEffect(void *, s32);
extern "C" void ApplySpriteOnce(struct Data_ApplySpriteOnce_arg0 *, s32);
extern "C" void StopSoundHandle_02005be0(struct Data_StopSoundHandle_02005be0_arg0 *, s32);
extern "C" void InitTextStringBuffer(struct Data_InitTextStringBuffer_arg0 *);
extern "C" void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
extern "C" void MoveWidgetToAbsolutePositionAlt(struct Data_MoveWidgetToAbsolutePositionAlt_arg0 *, s16, s32, u16, u8);
extern "C" void WriteRuleBits(s32, s32, s32, s32);
extern "C" void SetRect_0203734c(struct Data_SetRect_0203734c_arg0 *, M2C_UNK *, M2C_UNK *, s32, s32);
extern "C" void DrawSpriteText_020376c4(struct Data_DrawSpriteText_020376c4_arg0 *, M2C_UNK *, s32);
extern "C" void ResetEditorIdleTimer(struct Data_ResetEditorIdleTimer_arg0 *);
extern "C" void DrawTextDefaultFont(struct Data_DrawTextDefaultFont_arg0 *, s32, s32, s32, s32);
extern "C" void SwapHalfwords_021f0844(s16 *, s16 *);
extern "C" void StartEditorObjectMotionPreview(struct Data_func_ov019_021f908c_arg0 *);
extern "C" void SnapEditorRegionToGrid(struct Data_func_ov019_021fd3ac_arg0 *);
extern "C" void ResetEditorDragCursor(struct Data_func_ov019_022011e0_arg0 *, s32);
extern "C" void CloseEditorPopupWithSound(struct Data_func_ov019_02201864_arg0 *);


struct CallTable11 { virtual int method0(); virtual int method1(); virtual int method2(); virtual int method3(); virtual int method4(); virtual int method5(); virtual int method6(); virtual int method7(); virtual int method8(); virtual int method9(); virtual int method10(); virtual int method11(); };
extern "C" void BeginOrMoveEditorRectSelection(struct Data_func_ov019_021f0574_arg0 *arg0, struct Data_func_ov019_021f0574_arg1 *arg1) {
    s32 var_r0;

    if ((((CallTable11 *)((u8 *)arg0 + 0x37b8))->method11() != 0) || (((CallTable11 *)((u8 *)arg0 + 0x3928))->method11() != 0)) {
        arg1->field_21 &= ~0x40;
        return;
    }
    if (arg0->field_2b82c == 0) {
        arg0->field_2b82e = GetTouchOffsetX((struct Data_GetTouchOffsetX_arg0 *) arg1) + 0x60;
        arg0->field_2b830 = GetTouchOffsetY((struct Data_GetTouchOffsetY_arg0 *) arg1) + 0x40;
        arg0->field_2b832 = arg0->field_2b82e;
        arg0->field_2b834 = arg0->field_2b830;
        arg0->field_2b83e = 0;
        arg0->field_2b82c = 1;
        if (arg0->field_2b730 != 0x16) {
            SetControlVisibility((struct Data_SetControlVisibility_arg0 *) ((arg0->field_2b768 * 0x118) + (s32) (&arg0->padding_cb1[0x6F] + 0x5E000)), 0);
        }
        if (M2C_FIELD(&target_020c975c, u8 *, 0x78) != 0) {
            var_r0 = M2C_FIELD(&target_020c975c, s32 *, 0);
        } else {
            var_r0 = 0;
        }
        if (var_r0 & 0x300) {
            arg0->field_2b82e = (arg0->field_2b82e + 4) & ~7;
            arg0->field_2b830 = (arg0->field_2b830 + 4) & ~7;
        }
        ApplySpriteOnce((struct Data_ApplySpriteOnce_arg0 *) (&arg0->padding_0[0x9E0] + 0x2000), 0x2F);
        ResetEditorDragCursor((struct Data_func_ov019_022011e0_arg0 *) arg0, 1);
        return;
    }
    if (((s32) (GetTouchOffsetX((struct Data_GetTouchOffsetX_arg0 *) arg1) + 0x60) >= (s32) arg0->field_2b82e) && ((s32) (GetTouchOffsetX((struct Data_GetTouchOffsetX_arg0 *) arg1) + 0x60) <= (s32) arg0->field_2b832) && ((s32) (GetTouchOffsetY((struct Data_GetTouchOffsetY_arg0 *) arg1) + 0x40) >= (s32) arg0->field_2b830) && ((s32) (GetTouchOffsetY((struct Data_GetTouchOffsetY_arg0 *) arg1) + 0x40) <= (s32) arg0->field_2b834)) {
        arg0->field_2b83e = 1;
        arg0->field_2b836 = (u16) arg0->field_2b82e;
        arg0->field_2b83a = (u16) arg0->field_2b832;
        arg0->field_2b838 = (u16) arg0->field_2b830;
        arg0->field_2b83c = (u16) arg0->field_2b834;
        ApplySpriteOnce((struct Data_ApplySpriteOnce_arg0 *) (&arg0->padding_0[0x9E0] + 0x2000), 0x32);
        ResetEditorDragCursor((struct Data_func_ov019_022011e0_arg0 *) arg0, 1);
        return;
    }
    CloseEditorPopupWithSound((struct Data_func_ov019_02201864_arg0 *) arg0);
}