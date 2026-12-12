/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PositionSelectedObjectSlotMarker ov019_021efec4_usa_m2c_consensus_sweep_sp2p4_aggregate_s
#define GetEditorToolbarOffset target_02203634
#define IsObjectSlotUsed target_02030964
#define SetControlPositionAndRefresh target_0200ef44
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define RefreshObjectAnimationSlotPreviews target_021f8e24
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
s16 GetEditorToolbarOffset(void *);
s32 IsObjectSlotUsed(s32, s32);
void SetControlPositionAndRefresh(void *, s16, s16);
void MoveWidgetToAbsolutePositionAlt(void *, s16, s32, u16, u8);
void RefreshObjectAnimationSlotPreviews(void *);

void PositionSelectedObjectSlotMarker(void *arg0) {
    s32 temp_r1;

    temp_r1 = M2C_FIELD(arg0, s32 *, 0x2B814);
    if ((temp_r1 != -1) && (IsObjectSlotUsed(M2C_FIELD(&target_021cad24, s32 *, 0xB2C), temp_r1) != 0)) {
        SetControlPositionAndRefresh(arg0 + 0xD8D0, 0x100, GetEditorToolbarOffset(arg0));
        MoveWidgetToAbsolutePositionAlt(arg0 + 0xD8D0, 0, (s32) GetEditorToolbarOffset(arg0), 8U, 4U);
        M2C_FIELD(arg0, Copy2 *, 0xd984) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
        RefreshObjectAnimationSlotPreviews(arg0);
    }
}

