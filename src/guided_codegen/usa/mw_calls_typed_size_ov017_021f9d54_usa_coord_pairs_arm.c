/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EditorFramePreviewButtonHandler_021f9d54 ov017_021f9d54_usa_coord_pairs
#define PlaySoundEffect target_02005ba4
#define MoveSpriteToObjectPos target_0200f144
#define RefreshObjectAnimationPreviews target_021fe09c
#define ArrangeEditorFramePreviews target_021fe9f0
#define SetAnimationCallback target_0200ee5c_a2268080218
#define ClearObjectAnimationEntry target_0203039c
#define CountObjectAnimations target_02031408
#define GetObjectAnimationByte16 target_02031458
#define GetObjectFrameTileCount target_0203127c
#define GetObjectAnimationByte target_02030fec
#define SetAnimationActive target_0200ee2c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define RestartControlAnimation target_0200f274
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
#define RenderResizedAnimationFrames target_021fdd2c
#define RefreshObjectAnimationControls target_021fe5a8
#define UpdateEditorCopyCapacity target_021feef0
#define ShowObjectAnimationFrames target_021ff4e0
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
extern M2C_UNK target_021cad24;
extern M2C_UNK target_02205524;
extern s32 target_021a2ba0;
extern s32 target_021a2ba4;
extern s32 target_021a2c64;
extern s32 target_021cb850;
s32 target_0202f5e8(s32, s32, s32, s32, s32, u8, s32, s32);
s32 ClearObjectAnimationEntry(M2C_UNK *, s32, s32);
s32 CountObjectAnimations(s32, s32);
s32 GetObjectAnimationByte16(s32, s32, s32);
u16 GetObjectFrameTileCount(s32, s32);
u8 GetObjectAnimationByte(s32, s32);
void PlaySoundEffect(void *, s32);
void SetAnimationActive(void *, s32);
void target_0200ee5c(void *, s32, s32, s32);
void MoveWidgetToAbsolutePositionAlt(void *, s16, s32, u16, u8);
void MoveSpriteToObjectPos(void *, void *, u16, s32);
void RestartControlAnimation(void *, u16);
void ShowControlWithParams(void *, s32, s32, s32, u8);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
void RenderResizedAnimationFrames(void *, s32, s32, s32);
void RefreshObjectAnimationPreviews(void *);
void RefreshObjectAnimationControls(void *);
void ArrangeEditorFramePreviews(void *);
void UpdateEditorCopyCapacity(void *);
void ShowObjectAnimationFrames(void *, s32);

void EditorFramePreviewButtonHandler_021f9d54(void *arg0, void *arg1) {
    extern void SetAnimationCallback(void *, s32, Copy2);
    Copy2 local_0_2;


    u8 temp_r3;

    temp_r3 = M2C_FIELD(arg1, u8 *, 0xBC);
    if (target_021a2ba4 != temp_r3) {
        target_021a2ba4 = (s32) temp_r3;
        RefreshObjectAnimationPreviews(arg0);
        ArrangeEditorFramePreviews(arg0);
        MoveSpriteToObjectPos(arg0 + 0x7DD0, arg1, 8U, 4);
        local_0_2 = M2C_FIELD(&target_02205524, const Copy2 *, 0x220);
        local_0_2.word[1] = local_0_2.word[1] - 0x70;
        SetAnimationCallback(arg0 + 0x9B10, 0, local_0_2);
        PlaySoundEffect(arg0 + 0x2668, 0xE);
    }
}
