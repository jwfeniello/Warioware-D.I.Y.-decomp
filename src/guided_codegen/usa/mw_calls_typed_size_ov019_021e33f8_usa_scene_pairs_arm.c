/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleEditorPromptButtonWithSelection ov019_021e33f8_usa_scene_pairs
#define GetMessageString target_0200c3cc_a4
#define ConfigurePromptPositions_02038a28 target_02038a28
#define SetEditorPanelInputDisabled target_021e31d0_a4
#define ActivateButtonAndPlaySound target_02037bd4
#define GetEditorToolbarOffset target_02203634
#define IsObjectRuleSlotUsed target_02030a34
#define StopSoundHandle_02005be0 target_02005be0_a3
#define SetAnimationCallback target_0200ee5c_a3
#define SetupSuspendPanelSlide target_02202e2c_a2
#define PositionEditorPanel_0220421c target_0220421c_a2
#define SetEditorInputMode1 target_022043bc_a1
#define SetEditorBlendMode1 target_022043e8_a3
#define FillTilemapRange target_02008e20
#define SetControlVisibility target_0200ea20
#define SetAnimationActive target_0200ee2c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetEntryAnimation target_02011960
#define HideEditorPanelWithMotion target_02039864
#define ResetEditorIdleTimer target_02039d3c
#define InitEditorLayout target_021e943c
#define InvalidateEditorListItems target_021fc764
#define SlideEditorControl_02202ecc target_02202ecc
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_021a0b0c;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_0220b5e0;
extern s32 target_021a0ad0;
extern s32 target_021a2760;
extern s32 target_021a2c24;
extern s8 target_021a2b62;
s16 GetEditorToolbarOffset();
s32 IsObjectRuleSlotUsed();
s32 target_02206b60();
s8 *  GetMessageString(M2C_UNK *, s32, s32, s32);
void  StopSoundHandle_02005be0(void *, s32, s32);
void  SetAnimationCallback(void *, s32, s32);
void  SetEditorPanelInputDisabled(void *, s32, s32, s32);
void  SetupSuspendPanelSlide(void *, s32);
void  PositionEditorPanel_0220421c(void *, s32);
void  SetEditorInputMode1(s32);
void  SetEditorBlendMode1(s32, s32, s32);
void FillTilemapRange();
void SetControlVisibility();
void SetAnimationActive();
void MoveWidgetToAbsolutePositionAlt();
void SetEntryAnimation();
void ActivateButtonAndPlaySound();
void ConfigurePromptPositions_02038a28();
void HideEditorPanelWithMotion();
void ResetEditorIdleTimer();
void target_021e31d0();
void InitEditorLayout();
void InvalidateEditorListItems();
void SlideEditorControl_02202ecc();
void PositionEditorPanel_02204278();

void HandleEditorPromptButtonWithSelection(void *arg0, void *arg1) {
    Copy2 local_30_2;
    Copy2 local_28_2;
    Copy2 local_20_2;
    Copy2 local_18_2;
    s32 outgoing_14;
    s32 outgoing_10;
    s32 outgoing_c;
    s32 outgoing_8;
    s32 outgoing_4;
    s32 outgoing_0;








    s32 temp_r2;
    s32 temp_r2_2;
    s32 temp_r2_4;
    s32 temp_r5;
    s8 *temp_r2_3;
    s8 *temp_r2_5;

    temp_r5 = target_02206b60(arg0);
    temp_r2 = temp_r5;
    outgoing_0 = 0;
    ActivateButtonAndPlaySound(arg0, arg1, temp_r2, 1, outgoing_0);
    if (temp_r5 == 0) {
        target_021a2b62 = 2;
        SetEditorPanelInputDisabled(arg0, 1, (s32) &target_021a2b62, 2);
        (*(s32 *)&local_28_2.word[0]) = M2C_FIELD(&target_0220b5e0, s32 *, 0x450);
        (*(s32 *)&local_28_2.word[1]) = M2C_FIELD(&target_0220b5e0, s32 *, 0x454) - 0x70;
        (*(s32 *)&local_30_2.word[0]) = M2C_FIELD(&target_0220b5e0, s32 *, 0x4E0);
        temp_r2_2 = M2C_FIELD(&target_0220b5e0, s32 *, 0x4E4) - 0x70;
        (*(s32 *)&local_30_2.word[1]) = temp_r2_2;
        temp_r2_3 = GetMessageString(&target_021a2760, 0x140056, temp_r2_2, M2C_FIELD(&target_0220b5e0, s32 *, 0x4E0));
        outgoing_0 = (*(s32 *)&local_30_2.word[0]);
        outgoing_4 = (*(s32 *)&local_30_2.word[1]);
        outgoing_8 = (*(s32 *)&local_28_2.word[0]);
        outgoing_c = (*(s32 *)&local_28_2.word[1]);
        outgoing_10 = M2C_FIELD(&target_020bfc00, s32 *, 0);
        outgoing_14 = M2C_FIELD(&target_020bfc00, s32 *, 4);
        ConfigurePromptPositions_02038a28(arg0, arg0 + 0x299C, (s32) temp_r2_3, 0x280, local_30_2, local_28_2, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
        return;
    }
    target_021e31d0(arg0, 1);
    (*(s32 *)&local_18_2.word[0]) = M2C_FIELD(&target_0220b5e0, s32 *, 0x190);
    (*(s32 *)&local_18_2.word[1]) = M2C_FIELD(&target_0220b5e0, s32 *, 0x194) - 0x70;
    (*(s32 *)&local_20_2.word[0]) = M2C_FIELD(&target_0220b5e0, s32 *, 0x448);
    temp_r2_4 = M2C_FIELD(&target_0220b5e0, s32 *, 0x44C) - 0x70;
    (*(s32 *)&local_20_2.word[1]) = temp_r2_4;
    temp_r2_5 = GetMessageString(&target_021a2760, 0x140057, temp_r2_4, M2C_FIELD(&target_0220b5e0, s32 *, 0x448));
    outgoing_0 = (*(s32 *)&local_20_2.word[0]);
    outgoing_4 = (*(s32 *)&local_20_2.word[1]);
    outgoing_8 = (*(s32 *)&local_18_2.word[0]);
    outgoing_c = (*(s32 *)&local_18_2.word[1]);
    outgoing_10 = M2C_FIELD(&target_020bfc00, s32 *, 0);
    outgoing_14 = M2C_FIELD(&target_020bfc00, s32 *, 4);
    ConfigurePromptPositions_02038a28(arg0, arg0 + 0x299C, (s32) temp_r2_5, 0x280, local_20_2, local_18_2, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
}
