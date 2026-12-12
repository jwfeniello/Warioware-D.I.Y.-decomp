/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleMenuSlotSelection ov004_021e7ca8_usa_refined
#define GetSceneSelectionIndex_021ea4b8 target_021ea4b8
#define PlaySoundEffect target_02005ba4
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define GetMenuSlotValue target_021e7c00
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


extern s32 target_020c97d8;
extern u8 target_021a2b5d;
s16 GetSceneSelectionIndex_021ea4b8(void *, u8);
u16 GetMenuSlotValue(M2C_UNK *);
void PlaySoundEffect(void *, s32);
void MoveWidgetToAbsolutePositionAlt(void *, s16, s32, u16, u8);

void HandleMenuSlotSelection(void *arg0) {
    u8 temp_r5;
    s16 temp_r6;

    temp_r6 = M2C_FIELD(arg0, s16 *, 0x187B2);
    temp_r5 = target_021a2b5d;
    if ((s32) temp_r6 < (s32) GetMenuSlotValue(&target_020c97d8)) {
        M2C_FIELD(arg0, s16 *, 0x2B6E) = -3;
        if (M2C_FIELD(arg0, u8 *, 0x2B3F) != GetSceneSelectionIndex_021ea4b8(arg0, temp_r5)) {
            M2C_FIELD(arg0, s32 *, 0x2B54) = 1;
            MoveWidgetToAbsolutePositionAlt(arg0 + 0x23ABC, 0, -0x24, 3U, 1U);
        }
        PlaySoundEffect(arg0 + 0x120, 7);
        return;
    }
    M2C_FIELD(arg0, s16 *, 0x2B6E) = 3;
    if (GetSceneSelectionIndex_021ea4b8(arg0, temp_r5) != 0) {
        M2C_FIELD(arg0, s32 *, 0x2B54) = 2;
        MoveWidgetToAbsolutePositionAlt(arg0 + 0x23ABC, 0, 0x1C, 3U, 1U);
    }
    PlaySoundEffect(arg0 + 0x120, 7);
}

