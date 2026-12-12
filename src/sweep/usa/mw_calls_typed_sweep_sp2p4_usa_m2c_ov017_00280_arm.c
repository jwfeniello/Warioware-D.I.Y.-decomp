/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetScrollValueBottom_021fb984 ov017_021fb984_usa_m2c_sweep_sp2p4_byte
#define OpenFrameEditorObjectSelector_021fbbbc ov017_021fbbbc_usa_m2c_sweep_sp2p4_byte
#define OpenObjectAnimationSelector_021fbcb0 ov017_021fbcb0_usa_m2c_sweep_sp2p4_byte
#define ResetAnimationIfActive target_0200e460
#define SetAnimationActive target_0200ee2c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetModeIfChanged target_020176c4
#define PopulateObjectAnimationSelector target_021fd148
#define RenderResizedAnimationFrames target_021fdd2c
#define ShowObjectAnimationFrames target_021ff4e0
#define GetMessageString target_0200c3cc
#define GetObjectAnimationByte target_02030fec
#define SetSpriteAnimationIndex target_0200aa2c
#define DrawFrameEditorObjectName target_021fe188
#define SetFrameEditorPanelCallback target_021ff044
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 SetSpriteAnimationIndex();
 ResetAnimationIfActive();
 SetAnimationActive();
 MoveWidgetToAbsolutePositionAlt();
 SetModeIfChanged();
 PopulateObjectAnimationSelector();
 RenderResizedAnimationFrames();
 DrawFrameEditorObjectName();
 SetFrameEditorPanelCallback();
 ShowObjectAnimationFrames();
extern M2C_UNK target_021a2760;
extern M2C_UNK target_021cad24;
extern s32 target_021a2ba0;
extern s32 target_021a2c64;
s32 GetMessageString();
s32 GetObjectAnimationByte();

void SetScrollValueBottom_021fb984(void *arg0, s16 arg1) {
    M2C_FIELD(arg0, s16 *, 0xB62A) = arg1;
    SetSpriteAnimationIndex(((void *)arg0) + 0xAE68, M2C_FIELD(arg0, s16 *, 0xB62A));
}

void OpenFrameEditorObjectSelector_021fbbbc(void *arg0) {
    s32 temp_r5;

    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) & ~0x80);
    SetAnimationActive(((void *)arg0) + 0x2E80, 0);
    ResetAnimationIfActive(((void *)arg0) + 0x2E80);
    PopulateObjectAnimationSelector(arg0, target_021a2c64, target_021a2ba0);
    temp_r5 = GetObjectAnimationByte(M2C_FIELD(&target_021cad24, s32 *, 0xB2C), target_021a2c64);
    M2C_FIELD(arg0, s32 *, 0xFBD4) = (s32) target_021a2c64;
    RenderResizedAnimationFrames(arg0, temp_r5, 0, 0);
    ShowObjectAnimationFrames(arg0, temp_r5);
    DrawFrameEditorObjectName(arg0);
    SetFrameEditorPanelCallback(arg0, 0, 1, 1);
    MoveWidgetToAbsolutePositionAlt(((void *)arg0) + 0xA918, 0, 0, 8, 4);
    SetModeIfChanged(((void *)arg0) + 0x22E4, GetMessageString(&target_021a2760, 0x110000));
}

void OpenObjectAnimationSelector_021fbcb0(void *arg0) {
    s32 temp_r5;

    SetAnimationActive(((void *)arg0) + 0x2E80, 0);
    ResetAnimationIfActive(((void *)arg0) + 0x2E80);
    PopulateObjectAnimationSelector(arg0, target_021a2c64, target_021a2ba0);
    temp_r5 = GetObjectAnimationByte(M2C_FIELD(&target_021cad24, s32 *, 0xB2C), target_021a2c64);
    M2C_FIELD(arg0, s32 *, 0xFBD4) = (s32) target_021a2c64;
    RenderResizedAnimationFrames(arg0, temp_r5, 0, 0);
    ShowObjectAnimationFrames(arg0, temp_r5);
    MoveWidgetToAbsolutePositionAlt(((void *)arg0) + 0xA918, 0, 0, 8, 4);
    SetModeIfChanged(((void *)arg0) + 0x22E4, GetMessageString(&target_021a2760, 0x110000));
}

