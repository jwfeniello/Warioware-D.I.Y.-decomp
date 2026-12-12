/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSaveRecordWidget main_0203e9f4_usa_field_access
#define StartWidgetMotionDefault target_0200d75c
#define GetSaveRecordTableEntry target_0202a41c
#define UpdateAnimationTimer target_0200d814
#define SetControlVisibility target_0200ea20
#define SaveWidgetPositionAndReset target_0200ee98
#define GetMenuItemPositionY target_020402fc
#define GetKeyboardKeyXPosition target_02040340
#define IsUnlockRowComplete target_02029620
#define GetTouchHistoryEntry target_02005950
#define GetTouchPosition target_020059b4
#define _s32_div_f target_020b3f68
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlPositionAndRefresh target_0200ef44
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetBgScrollFromWidgetC4 target_0200fba4
#define SetEntryAnimation target_02011960
#define CancelPendingSaveOperation target_0202c010
#define UpdateKeyboardDragSprite target_0203e504
#define UpdateSliderControlDrag target_0203e670
#define NextPage target_0203e838
#define CopyTilemapRowAtPosition target_0203fd00
#define UpdateKeyboardPageArrows target_0203fe00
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
struct Data_GetTouchPosition_arg0 {
    u8 padding_0[2068];
    u32 field_814;
};
struct Data_GetTouchPosition_result {
    s16 field_0;
    s16 field_2;
    u16 field_4;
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
struct Data_SetControlPositionAndRefresh_arg0 {
    u8 padding_0[20];
    u16 field_14;
    u16 field_16;
    u8 padding_18[12];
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
struct Data_CancelPendingSaveOperation_arg0_field28b60 {
    u8 padding_0[28];
    u32 field_1c;
};
struct Data_CancelPendingSaveOperation_arg0 {
    u8 padding_0[166680];
    u32 field_28b18;
    u8 padding_28b1c[68];
    struct Data_CancelPendingSaveOperation_arg0_field28b60 * field_28b60;
    u32 field_28b64;
};
struct Data_func_0203e2dc_arg0_field89b4 {
    u8 padding_0[44];
    u32 field_2c;
};
struct Data_func_0203e2dc_arg0_field8b24 {
    u8 padding_0[44];
    u32 field_2c;
};
struct Data_func_0203e2dc_arg0_field8c94 {
    u8 padding_0[44];
    u32 field_2c;
};
struct Data_func_0203e2dc_arg0_field8e04 {
    u8 padding_0[44];
    u32 field_2c;
};
struct Data_func_0203e2dc_arg0_field8f74 {
    u8 padding_0[44];
    u32 field_2c;
};
struct Data_func_0203e2dc_arg0_field9254 {
    u8 padding_0[44];
    u32 field_2c;
};
struct Data_func_0203e2dc_arg0_field93c4 {
    u8 padding_0[44];
    u32 field_2c;
};
struct Data_func_0203e2dc_arg0 {
    u8 padding_0[35252];
    struct Data_func_0203e2dc_arg0_field89b4 * field_89b4;
    u8 padding_89b8[364];
    struct Data_func_0203e2dc_arg0_field8b24 * field_8b24;
    u8 padding_8b28[364];
    struct Data_func_0203e2dc_arg0_field8c94 * field_8c94;
    u8 padding_8c98[364];
    struct Data_func_0203e2dc_arg0_field8e04 * field_8e04;
    u8 padding_8e08[364];
    struct Data_func_0203e2dc_arg0_field8f74 * field_8f74;
    u8 padding_8f78[732];
    struct Data_func_0203e2dc_arg0_field9254 * field_9254;
    u8 padding_9258[364];
    struct Data_func_0203e2dc_arg0_field93c4 * field_93c4;
    u8 padding_93c8[1480];
    u32 field_9990;
    u8 padding_9994[11];
    u8 field_999f;
    u8 padding_99a0[8];
    s32 field_99a8;
    u32 field_99ac;
    u32 field_99b0;
};
struct Data_func_0203e2dc_arg1 {
    u8 padding_0[30];
    u8 field_1e;
    u8 padding_1f[2];
    u8 field_21;
    u8 padding_22[2];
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
    u8 padding_4c[112];
    u8 field_bc;
};
struct Data_UpdateKeyboardDragSprite_arg1_field4 {
    u8 padding_0[20];
    s16 field_14;
};
struct Data_UpdateKeyboardDragSprite_arg1 {
    u8 padding_0[4];
    struct Data_UpdateKeyboardDragSprite_arg1_field4 * field_4;
    u8 padding_8[12];
    s16 field_14;
    s16 field_16;
    u8 padding_18[32];
    s16 field_38;
    s16 field_3a;
    u8 padding_3c[128];
    u8 field_bc;
};
struct Data_UpdateKeyboardDragSprite_arg0 {
    u8 padding_0[88];
    u32 field_58;
    u8 padding_5c[34748];
    s16 field_8818;
    s16 field_881a;
    u8 padding_881c[32];
    s16 field_883c;
    s16 field_883e;
    u8 padding_8840[12];
    u32 field_884c;
    u8 padding_8850[2216];
    u16 field_90f8;
    u16 field_90fa;
    u8 padding_90fc[2192];
    s32 field_998c;
    u8 padding_9990[8];
    s32 field_9998;
    u8 padding_999c[16];
    u32 field_99ac;
    u8 padding_99b0[24];
    u32 field_99c8;
    s32 field_99cc;
};
struct Data_UpdateSliderControlDrag_arg0 {
    u8 padding_0[88];
    u32 field_58;
    u8 padding_5c[34748];
    s16 field_8818;
    s16 field_881a;
    u8 padding_881c[32];
    s16 field_883c;
    s16 field_883e;
    u8 padding_8840[12];
    u32 field_884c;
    u8 padding_8850[2216];
    u16 field_90f8;
    u16 field_90fa;
    u8 padding_90fc[2192];
    s32 field_998c;
    u8 padding_9990[8];
    u32 field_9998;
    u8 padding_999c[16];
    u32 field_99ac;
    u8 padding_99b0[24];
    u32 field_99c8;
    s32 field_99cc;
};
struct Data_NextPage_arg0 {
    u8 padding_0[88];
    u32 field_58;
    u8 padding_5c[34748];
    s16 field_8818;
    s16 field_881a;
    u8 padding_881c[32];
    s16 field_883c;
    s16 field_883e;
    u8 padding_8840[12];
    u32 field_884c;
    u8 padding_8850[2216];
    u16 field_90f8;
    u16 field_90fa;
    u8 padding_90fc[2192];
    s32 field_998c;
    u8 padding_9990[8];
    u32 field_9998;
    u8 padding_999c[16];
    u32 field_99ac;
    u8 padding_99b0[24];
    u32 field_99c8;
    s32 field_99cc;
};
struct Data_ShowSaveRecordWidget_arg0 {
    u8 padding_0[38216];
    s16 field_9548;
    s16 field_954a;
    u8 padding_954c[12];
    u32 field_9558;
    u32 field_955c;
    u8 field_9560;
    u8 padding_9561[7];
    u16 field_9568;
    u8 padding_956a[2];
    s16 field_956c;
    s16 field_956e;
    u16 field_9570;
    u8 padding_9572[2];
    u8 field_9574;
    u8 padding_9575[7];
    u32 field_957c;
    u8 padding_9580[104];
    u32 field_95e8;
    u32 field_95ec;
    u8 padding_95f0[212];
    u8 field_96c4;
    u8 field_96c5;
    u8 padding_96c6[702];
    u32 field_9984;
    u8 padding_9988[22];
    u8 field_999e;
    u8 padding_999f[65];
    u32 field_99e0;
};
struct Data_func_0203eaec_arg0_fielde4 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[2];
    u16 field_a;
    u16 field_c;
    u16 field_e;
};
struct Data_func_0203eaec_arg0_field89b4 {
    u8 padding_0[44];
    u32 field_2c;
};
struct Data_func_0203eaec_arg0_field89b8 {
    u8 padding_0[20];
    s16 field_14;
};
struct Data_func_0203eaec_arg0_field8b24 {
    u8 padding_0[44];
    u32 field_2c;
};
struct Data_func_0203eaec_arg0_field8b28 {
    u8 padding_0[20];
    s16 field_14;
};
struct Data_func_0203eaec_arg0_field8c94 {
    u8 padding_0[44];
    u32 field_2c;
};
struct Data_func_0203eaec_arg0_field8c98 {
    u8 padding_0[20];
    s16 field_14;
};
struct Data_func_0203eaec_arg0_field8e04 {
    u8 padding_0[44];
    u32 field_2c;
};
struct Data_func_0203eaec_arg0_field8e08 {
    u8 padding_0[20];
    s16 field_14;
};
struct Data_func_0203eaec_arg0_field8f74 {
    u8 padding_0[44];
    u32 field_2c;
};
struct Data_func_0203eaec_arg0_field8f78 {
    u8 padding_0[20];
    s16 field_14;
};
struct Data_func_0203eaec_arg0_field9254 {
    u8 padding_0[44];
    u32 field_2c;
};
struct Data_func_0203eaec_arg0_field93c4 {
    u8 padding_0[44];
    u32 field_2c;
};
struct Data_func_0203eaec_arg0 {
    u8 padding_0[33];
    u8 field_21;
    u8 padding_22[54];
    u32 field_58;
    u8 padding_5c[136];
    struct Data_func_0203eaec_arg0_fielde4 * field_e4;
    u8 padding_e8[34608];
    s16 field_8818;
    u16 field_881a;
    u8 padding_881c[32];
    s16 field_883c;
    u8 padding_883e[374];
    struct Data_func_0203eaec_arg0_field89b4 * field_89b4;
    struct Data_func_0203eaec_arg0_field89b8 * field_89b8;
    u8 padding_89bc[180];
    u8 field_8a70;
    u8 padding_8a71[179];
    struct Data_func_0203eaec_arg0_field8b24 * field_8b24;
    struct Data_func_0203eaec_arg0_field8b28 * field_8b28;
    u8 padding_8b2c[180];
    u8 field_8be0;
    u8 padding_8be1[179];
    struct Data_func_0203eaec_arg0_field8c94 * field_8c94;
    struct Data_func_0203eaec_arg0_field8c98 * field_8c98;
    u8 padding_8c9c[180];
    u8 field_8d50;
    u8 padding_8d51[179];
    struct Data_func_0203eaec_arg0_field8e04 * field_8e04;
    struct Data_func_0203eaec_arg0_field8e08 * field_8e08;
    u8 padding_8e0c[180];
    u8 field_8ec0;
    u8 padding_8ec1[179];
    struct Data_func_0203eaec_arg0_field8f74 * field_8f74;
    struct Data_func_0203eaec_arg0_field8f78 * field_8f78;
    u8 padding_8f7c[180];
    u8 field_9030;
    u8 padding_9031[547];
    struct Data_func_0203eaec_arg0_field9254 * field_9254;
    u8 padding_9258[28];
    u8 field_9274;
    u8 field_9275;
    u8 padding_9276[334];
    struct Data_func_0203eaec_arg0_field93c4 * field_93c4;
    u8 padding_93c8[28];
    u8 field_93e4;
    u8 field_93e5;
    u8 padding_93e6[1446];
    s32 field_998c;
    u8 padding_9990[8];
    s32 field_9998;
    u8 padding_999c[16];
    u32 field_99ac;
    u8 padding_99b0[24];
    u32 field_99c8;
    s32 field_99cc;
};
struct Data_CopyTilemapRowAtPosition_arg0_fielde4 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[2];
    u16 field_a;
    u16 field_c;
    u16 field_e;
};
struct Data_CopyTilemapRowAtPosition_arg0 {
    u8 padding_0[228];
    struct Data_CopyTilemapRowAtPosition_arg0_fielde4 * field_e4;
    u8 padding_e8[34608];
    s16 field_8818;
    u8 padding_881a[34];
    s16 field_883c;
};
struct Data_UpdateKeyboardPageArrows_arg0 {
    u8 padding_0[34840];
    s16 field_8818;
    u8 padding_881a[34];
    s16 field_883c;
    u8 padding_883e[2614];
    u8 field_9274;
    u8 field_9275;
    u8 padding_9276[366];
    u8 field_93e4;
    u8 field_93e5;
    u8 padding_93e6[1458];
    u32 field_9998;
};
struct Data_func_0203fe68_arg0 {
    u8 padding_0[39300];
    u32 field_9984;
    u32 field_9988;
};
struct Data_func_0203ff2c_arg0 {
    u8 padding_0[34104];
    s16 field_8538;
    s16 field_853a;
    u8 padding_853c[8];
    u8 field_8544;
    u8 field_8545;
    u8 padding_8546[22];
    s16 field_855c;
    s16 field_855e;
    u8 padding_8560[12];
    u32 field_856c;
    u8 padding_8570[4792];
    u16 field_9828;
    u16 field_982a;
    u8 padding_982c[8];
    u8 field_9834;
    u8 field_9835;
    u8 padding_9836[354];
    s32 field_9998;
    u8 padding_999c[24];
    u8 field_99b4;
};
struct Data_func_0204020c_arg0 {
    u8 padding_0[35128];
    u32 field_8938;
    u32 field_893c;
};
struct Data_GetMenuItemPositionY_arg0 {
    u8 padding_0[39320];
    s32 field_9998;
};
struct Data_GetKeyboardKeyXPosition_arg0 {
    u8 padding_0[39320];
    s32 field_9998;
};
struct Data_func_02040520_arg0_field9534 {
    u8 padding_0[40];
    u32 field_28;
};
struct Data_func_02040520_arg0 {
    u8 padding_0[38196];
    struct Data_func_02040520_arg0_field9534 * field_9534;
    u8 padding_9538[12];
    s16 field_9544;
    s16 field_9546;
    u8 padding_9548[1110];
    u8 field_999e;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c1bf4;
extern M2C_UNK target_020c1c1c;
extern M2C_UNK target_020c975c;
extern struct Data_GetTouchHistoryEntry_arg0 target_020c97d8;
extern struct Data_CancelPendingSaveOperation_arg0 target_021a2d24;
extern u64 target_020b3f68_pair();
s16 GetMenuItemPositionY(struct Data_GetMenuItemPositionY_arg0 *, u8, s32);
s16 GetKeyboardKeyXPosition(struct Data_GetKeyboardKeyXPosition_arg0 *, u8, s32);
s32 IsUnlockRowComplete(void *, s32, s32);
struct Data_GetTouchHistoryEntry_result * GetTouchHistoryEntry(struct Data_GetTouchHistoryEntry_arg0 *, s32);
struct Data_GetTouchPosition_result * GetTouchPosition(struct Data_GetTouchPosition_arg0 *);
u16 GetSaveRecordTableEntry(M2C_UNK *, s32, s32);
u8 * _s32_div_f(s32, s32);
void SetSpriteAnimationIndex(struct Data_SetSpriteAnimationIndex_arg0 *, s16);
void StartWidgetMotionDefault(struct Data_StartWidgetMotionDefault_arg0 *, u8, s32, s32, s32, s32);
void UpdateAnimationTimer(struct Data_UpdateAnimationTimer_arg0 *);
void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
void SaveWidgetPositionAndReset(struct Data_SaveWidgetPositionAndReset_arg0 *);
void SetControlPositionAndRefresh(struct Data_SetControlPositionAndRefresh_arg0 *, s16, s16);
void MoveWidgetToAbsolutePositionAlt(struct Data_MoveWidgetToAbsolutePositionAlt_arg0 *, s16, s32, u16, u8);
void SetBgScrollFromWidgetC4(void *);
void SetEntryAnimation(struct Data_SetEntryAnimation_arg0 *, s32, s32);
void CancelPendingSaveOperation(struct Data_CancelPendingSaveOperation_arg0 *);
void UpdateKeyboardDragSprite(struct Data_UpdateKeyboardDragSprite_arg0 *, struct Data_UpdateKeyboardDragSprite_arg1 *);
void UpdateSliderControlDrag(struct Data_UpdateSliderControlDrag_arg0 *, u32 *);
void NextPage(struct Data_NextPage_arg0 *, u32 *);
void CopyTilemapRowAtPosition(struct Data_CopyTilemapRowAtPosition_arg0 *);
void UpdateKeyboardPageArrows(struct Data_UpdateKeyboardPageArrows_arg0 *);


struct WordPair {u32 first,second;};

void ShowSaveRecordWidget(struct Data_ShowSaveRecordWidget_arg0 *arg0) {
    s32 outgoing_4;
    s32 outgoing_0;
    s32 var_r1;

    SaveWidgetPositionAndReset((struct Data_SaveWidgetPositionAndReset_arg0 *) (&arg0->padding_0[0x134] + 0x9400));
    UpdateAnimationTimer((struct Data_UpdateAnimationTimer_arg0 *) (&arg0->padding_0[0x158] + 0x9400));
    outgoing_0 = 0;
    outgoing_4 = 1;
    StartWidgetMotionDefault((struct Data_StartWidgetMotionDefault_arg0 *) (&arg0->padding_0[0x158] + 0x9400), 0U, -1, 0, outgoing_0, outgoing_4);
    outgoing_0 = 0;
    outgoing_4 = 1;
    StartWidgetMotionDefault((struct Data_StartWidgetMotionDefault_arg0 *) (&arg0->padding_0[0x158] + 0x9400), 0x10U, -1, -2, outgoing_0, outgoing_4);
    outgoing_0 = 0;
    outgoing_4 = 1;
    StartWidgetMotionDefault((struct Data_StartWidgetMotionDefault_arg0 *) (&arg0->padding_0[0x158] + 0x9400), 0x20U, -1, 0, outgoing_0, outgoing_4);
    arg0->field_9560 |= 2;
    {*(struct WordPair *)&arg0->field_95e8 = *(const struct WordPair *)&target_020bfc00;}
    if ((arg0->field_999e != 0) && (GetSaveRecordTableEntry((s32 *) arg0->field_99e0, (s32) arg0->field_9984, 0x5A) != 0)) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_0[0x2A4] + 0x9400), var_r1);
}
