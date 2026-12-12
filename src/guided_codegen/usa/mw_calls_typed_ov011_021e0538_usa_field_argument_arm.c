/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetSceneSelectionState ov011_021e0538_usa_field_argument
#define UpdateAnimationTimer target_0200d814
#define SetSceneViewModeControls target_021e3190
#define RequestSceneMode target_02002298
#define PlaySoundEffect target_02005ba4
#define PlaySoundEffectAlt target_02005bb0
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define SetAnimationActive target_0200ee2c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define RestartControlAnimation target_0200f274
#define SetRecordSlotHalfword target_0202a3dc
#define UpdatePaletteScrollAnimation target_020378f8
#define ActivateButtonAndPlaySound target_02037bd4
#define DrawEditorPromptBackground target_02038ca0
#define UpdateSceneLayerScroll target_02038cf0
#define UpdateScrollWithSpeedButton target_02038d04
#define ReleaseHandleAlt target_0208c2dc
#define MemCopy32 target_020955c4
#define GetMessageString target_0200c3cc
#define GetSaveRecordSize target_0202d410
#define GetRecordSlotHalfword target_0202a3f0
#define IncrementCounter target_02039d4c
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


M2C_UNK RequestSceneMode();
M2C_UNK PlaySoundEffect();
M2C_UNK PlaySoundEffectAlt();
M2C_UNK SetSpriteAnimationIndex();
M2C_UNK SetControlVisibility();
M2C_UNK SetAnimationActive();
M2C_UNK MoveWidgetToAbsolutePositionAlt();
M2C_UNK RestartControlAnimation();
M2C_UNK SetRecordSlotHalfword();
M2C_UNK UpdatePaletteScrollAnimation();
M2C_UNK ActivateButtonAndPlaySound();
M2C_UNK DrawEditorPromptBackground();
M2C_UNK UpdateSceneLayerScroll();
M2C_UNK UpdateScrollWithSpeedButton();
M2C_UNK ReleaseHandleAlt();
M2C_UNK MemCopy32();
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_0219f0f0;
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_021a2760;
extern M2C_UNK target_021a2b3c;
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021e5540;
extern M2C_UNK target_021ecd00;
extern s32 target_021a2b94;
extern s32 target_021a2b98;
extern s32 target_021a2bec;
extern s32 target_021a2c34;
extern s32 target_021a2c60;
extern s8 target_020c0b55;
extern s8 target_020c0b56;
extern s8 target_021a2b67;
extern s8 target_021a2b68;
s32 GetMessageString();
s32 GetSaveRecordSize();
u16 GetRecordSlotHalfword();
u32 IncrementCounter();
void UpdateAnimationTimer(void *);
void SetSceneViewModeControls(void *, u8);

void ResetSceneSelectionState(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s8 *, 0x150BC) = 0;
    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) & ~0x80);
    UpdateAnimationTimer(arg1 + 0x24);
    M2C_FIELD(arg0, s8 *, 0x14948) = 0;
    SetSceneViewModeControls(arg0, M2C_FIELD(arg0, s8 *, 0x14948));
}
